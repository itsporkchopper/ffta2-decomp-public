#include "menu_widget_kinds.h"

typedef struct MenuWidgetTransitionWords {
    u16 descriptorWords[8];
} MenuWidgetTransitionWords;

extern u32 MenuWidget_GetTimedEntryFlowLayoutResource(void);
extern u32 MenuWidget_GetGridContentFlowLayoutResource(void);
extern u32 ClanPub_GetResource(void);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, void *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetVisibleWithChildren(UiElement *element, u8 visible);
extern u32 Graphics_AdvancePolygonId(void);
extern u32 UiElement_ApplyReferencedImageListAttributesThunk(UiCallbackElement *element, u32 attributeMode, u32 attributeValue);
extern void MenuWidget_SetContentPanelVariant(MenuWidgetContentPanel *contentPanel, u32 menuKind, u32 contentId);
extern void MenuWidget_RefreshEntryContentPanel(MenuWidgetContentPanel *contentPanel);
extern void UiObj_SetRect(MenuWidgetContentPanel *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(MenuWidgetContentPanel *object, MenuWidgetTransitionWords *transitionDescriptors);
extern void UiObj_SetDrawPriority(MenuWidgetContentPanel *object, u32 drawPriority);
extern void UiObj_ShowTree(MenuWidgetContentPanel *object);
extern void UiObj_HideTree(MenuWidgetContentPanel *object);
extern void UiElement_UpdateImagePolygonIds(UiElement *element);
extern void UiObj_SaveRenderCounters(MenuWidgetContentPanel *object);
extern void UiObj_RestoreRenderCounters(MenuWidgetContentPanel *object);
extern void UiObj_Destroy(MenuWidgetContentPanel *object);
extern u32 Stub_ReturnZero(MenuWidgetContentPanel *a, u32 b);
extern u8 gMenuWidgetResourceSource[];
extern u16 gMenuWidgetContentPanelVisibilityElementIds[];
extern u8 gMenuWidgetContentPanelVisibilityRouteValues[];
extern MenuWidgetTransitionWords gMenuWidgetContentPanelTransitions;

#define PANEL_ELEMENT(id) UiElement_FindById(&window->widget.object.elementStorage, id)

#pragma opt_strength_reduction off
u32 MenuWidget_HandleContentPanelMessage(MenuWidgetContentPanel *window, u32 *message)
{
    switch (message[0]) {
    case 1: {
        u8 *initArgs = (u8 *)message[1];
        UiLayoutHeader *layoutRect;
        u32 layoutResource;
        u32 elementIndex;
        MenuWidgetTransitionWords transitionWords;
        window->widget.kind = MENU_WIDGET_KIND_CONTENT_PANEL;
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
            layoutRect = UiElements_BuildFromLayout(&window->widget.object.elementStorage, layoutResource, 10, window);
        }
        elementIndex = 0;
        goto cnd;
bdy:
        {
            u32 visible;
            UiElement *element = PANEL_ELEMENT(gMenuWidgetContentPanelVisibilityElementIds[elementIndex]);
            visible = 0;
            if (gMenuWidgetContentPanelVisibilityRouteValues[elementIndex] == gMenuWidgetResourceSource[1]) {
                visible = 1;
            }
            UiElement_SetVisibleWithChildren(element, visible);
            if (visible != 0 && gMenuWidgetResourceSource[0] != 2) {
                UiElement_ApplyReferencedImageListAttributesThunk((UiCallbackElement *)element, 2, Graphics_AdvancePolygonId());
            }
        }
        elementIndex++;
cnd:
        if (elementIndex < 2) goto bdy;
        PANEL_ELEMENT(0x52)->visible = 0;
        window->widget.lifecycleWord = 0;
        MenuWidget_SetContentPanelVariant(window, initArgs[0], *(u16 *)(initArgs + 2));
        MenuWidget_RefreshEntryContentPanel(window);
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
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
        window->widget.lifecycleFlags.ready = 1;
        break;
    case 8:
        if (window->widget.lifecycleFlags.closeRequested) {
            UiObj_HideTree(window);
            window->widget.lifecycleFlags.closeRequested = 0;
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
        window->widget.lifecycleFlags.closed = 1;
        if (window->widget.lifecycleFlags.destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
#pragma opt_strength_reduction reset
