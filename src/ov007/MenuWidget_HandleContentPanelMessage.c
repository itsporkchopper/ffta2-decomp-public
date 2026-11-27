#include "types.h"

typedef struct MenuWidgetVisibilityElementAccess {
    u32 pad[2];
    u32 lo : 22;
    u32 visible : 1;
    u32 hi : 9;
} MenuWidgetVisibilityElementAccess;
typedef struct MenuWidgetContentPanelAccess {
    u8 pad0[0x7c];
    u8 widgetKind;
    u8 pad1[3];
    s32 ready : 1;
    s32 closeRequested : 1;
    s32 closing : 1;
    s32 closed : 1;
    s32 destroyWhenClosed : 1;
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
    u16 descriptorWords[8];
} MenuWidgetTransitionWords;

extern u32 MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern u32 MenuWidget_GetGridContentFlowLayoutResource(void);
extern u32 ClanPub_GetResource(void);
extern MenuWidgetLayoutRectAccess *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, void *parentObject);
extern MenuWidgetVisibilityElementAccess *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetVisibleWithChildren(MenuWidgetVisibilityElementAccess *element, u8 visible);
extern u32 Graphics_AdvancePolygonId(void);
extern void UiElement_ApplyReferencedImageListAttributesThunk(MenuWidgetVisibilityElementAccess *element, u32 attributeMode, u32 attributeValue);
extern void MenuWidget_SetContentPanelVariant(MenuWidgetContentPanelAccess *contentPanel, u32 menuKind, u32 contentId);
extern void MenuWidget_RefreshEntryContentPanel(MenuWidgetContentPanelAccess *contentPanel);
extern void UiObj_SetRect(MenuWidgetContentPanelAccess *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(MenuWidgetContentPanelAccess *object, MenuWidgetTransitionWords *transitionDescriptors);
extern void UiObj_SetDrawPriority(MenuWidgetContentPanelAccess *object, u32 drawPriority);
extern void UiObj_ShowTree(MenuWidgetContentPanelAccess *object);
extern void UiObj_HideTree(MenuWidgetContentPanelAccess *object);
extern void UiElement_UpdateImagePolygonIds(MenuWidgetVisibilityElementAccess *element);
extern void UiObj_SaveRenderCounters(MenuWidgetContentPanelAccess *object);
extern void UiObj_RestoreRenderCounters(MenuWidgetContentPanelAccess *object);
extern void UiObj_Destroy(MenuWidgetContentPanelAccess *object);
extern u32 Stub_ReturnZero(MenuWidgetContentPanelAccess *a, u32 b);
extern u8 gMenuWidgetResourceSource[];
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
        window->widgetKind = 5;
        switch (gMenuWidgetResourceSource[0]) {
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
            if (gMenuWidgetContentPanelVisibilityRouteValues[elementIndex] == gMenuWidgetResourceSource[1]) {
                visible = 1;
            }
            UiElement_SetVisibleWithChildren(element, visible);
            if (visible != 0 && gMenuWidgetResourceSource[0] != 2) {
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
        if (gMenuWidgetResourceSource[0] != 2) {
            UiObj_SetDrawPriority(window, 0x63);
        } else {
            UiObj_SetDrawPriority(window, 0x65);
        }
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        window->ready = 1;
        break;
    case 8:
        if (window->closeRequested) {
            UiObj_HideTree(window);
            window->closeRequested = 0;
        }
        break;
    case 10:
        if (gMenuWidgetResourceSource[0] == 2) {
            UiElement_UpdateImagePolygonIds(PANEL_ELEMENT(0x40));
        } else {
            UiObj_SaveRenderCounters(window);
        }
        break;
    case 11:
        if (gMenuWidgetResourceSource[0] != 2) {
            UiObj_RestoreRenderCounters(window);
        }
        break;
    case 6:
        window->closed = 1;
        if (window->destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
#pragma opt_strength_reduction reset
