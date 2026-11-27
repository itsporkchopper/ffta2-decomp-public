#include "types.h"

typedef struct MenuWidgetVisibilityElementAccess {
    u32 pad[2];
    u32 lo : 22;
    u32 visible : 1;
    u32 hi : 9;
} MenuWidgetVisibilityElementAccess;
typedef struct MenuWidgetContentPanelAccess {
    u8 pad0[0x7c];
    u8 f7c;
    u8 pad1[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
} MenuWidgetContentPanelAccess;
typedef struct MenuWidgetLayoutRectAccess {
    u8 pad[4];
    s16 x;
    s16 y;
    u16 width;
    u16 height;
} MenuWidgetLayoutRectAccess;
typedef struct MenuWidgetTransitionWords {
    u16 a[8];
} MenuWidgetTransitionWords;

extern u32 MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern u32 MenuWidget_GetGridContentFlowLayoutResource(void);
extern u32 ClanPub_GetResource(void);
extern MenuWidgetLayoutRectAccess *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern MenuWidgetVisibilityElementAccess *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(MenuWidgetVisibilityElementAccess *o, u8 a);
extern u32 Graphics_AdvancePolygonId(void);
extern void UiElement_ApplyReferencedImageListAttributesThunk(MenuWidgetVisibilityElementAccess *o, u32 a, u32 b);
extern void MenuWidget_SetContentPanelVariant(MenuWidgetContentPanelAccess *a, u32 b, u32 c);
extern void MenuWidget_RefreshEntryContentPanel(MenuWidgetContentPanelAccess *a);
extern void UiObj_SetRect(MenuWidgetContentPanelAccess *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ConfigureTransitions(MenuWidgetContentPanelAccess *a, MenuWidgetTransitionWords *b);
extern void UiObj_SetDrawPriority(MenuWidgetContentPanelAccess *a, u32 b);
extern void UiObj_ShowTree(MenuWidgetContentPanelAccess *a);
extern void UiObj_HideTree(MenuWidgetContentPanelAccess *a);
extern void UiElement_UpdateImagePolygonIds(MenuWidgetVisibilityElementAccess *o);
extern void UiObj_SaveRenderCounters(MenuWidgetContentPanelAccess *a);
extern void UiObj_RestoreRenderCounters(MenuWidgetContentPanelAccess *a);
extern void UiObj_Destroy(MenuWidgetContentPanelAccess *a);
extern u32 Stub_ReturnZero(MenuWidgetContentPanelAccess *a, u32 b);
extern u8 data_ov007_02142970[];
extern u16 gMenuWidgetContentPanelVisibilityElementIds[];
extern u8 gMenuWidgetContentPanelVisibilityRouteValues[];
extern MenuWidgetTransitionWords gMenuWidgetContentPanelTransitions;

#define PANEL_ELEMENT(id) UiElement_FindById((u8 *)window + 0x24, id)

#pragma opt_strength_reduction off
u32 MenuWidget_HandleContentPanelMessage(MenuWidgetContentPanelAccess *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        MenuWidgetLayoutRectAccess *layoutRect;
        u32 layoutResource;
        u32 elementIndex;
        MenuWidgetTransitionWords transitionWords;
        window->f7c = 5;
        switch (data_ov007_02142970[0]) {
        case 0:
            layoutResource = MenuWidget_GetTimedEntryFlowLayoutResource();
            break;
        case 1:
            layoutResource = MenuWidget_GetGridContentFlowLayoutResource();
            break;
        case 2:
            layoutResource = ClanPub_GetResource();
            break;
        default:
            layoutResource = 0;
            break;
        }
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout((u8 *)window + 0x24, layoutResource, 10, window);
        }
        elementIndex = 0;
        goto cnd;
bdy:
        {
            u32 visible;
            MenuWidgetVisibilityElementAccess *element = PANEL_ELEMENT(gMenuWidgetContentPanelVisibilityElementIds[elementIndex]);
            visible = 0;
            if (gMenuWidgetContentPanelVisibilityRouteValues[elementIndex] == data_ov007_02142970[1]) {
                visible = 1;
            }
            UiElement_SetVisibleWithChildren(element, visible);
            if (visible != 0 && data_ov007_02142970[0] != 2) {
                UiElement_ApplyReferencedImageListAttributesThunk(element, 2, Graphics_AdvancePolygonId());
            }
        }
        elementIndex++;
cnd:
        if (elementIndex < 2) goto bdy;
        PANEL_ELEMENT(0x52)->visible = 0;
        *(u32 *)((u8 *)window + 0x80) = 0;
        MenuWidget_SetContentPanelVariant(window, initArgs[0], *(u16 *)(initArgs + 2));
        MenuWidget_RefreshEntryContentPanel(window);
        UiObj_SetRect(window, layoutRect->x, layoutRect->y, layoutRect->width, layoutRect->height);
        transitionWords = gMenuWidgetContentPanelTransitions;
        UiObj_ConfigureTransitions(window, &transitionWords);
        if (data_ov007_02142970[0] != 2) {
            UiObj_SetDrawPriority(window, 0x63);
        } else {
            UiObj_SetDrawPriority(window, 0x65);
        }
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        window->b0 = 1;
        break;
    case 8:
        if (window->b1) {
            UiObj_HideTree(window);
            window->b1 = 0;
        }
        break;
    case 10:
        if (data_ov007_02142970[0] == 2) {
            UiElement_UpdateImagePolygonIds(PANEL_ELEMENT(0x40));
        } else {
            UiObj_SaveRenderCounters(window);
        }
        break;
    case 11:
        if (data_ov007_02142970[0] != 2) {
            UiObj_RestoreRenderCounters(window);
        }
        break;
    case 6:
        window->b3 = 1;
        if (window->b4) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
#pragma opt_strength_reduction reset
