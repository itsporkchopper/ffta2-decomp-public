#include "menu_widget_kinds.h"

extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, MenuWidgetCellOverlay *parentObject);
extern void UiObj_SetRect(MenuWidgetCellOverlay *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(MenuWidgetCellOverlay *treeCursor);
extern void UiObj_Destroy(MenuWidgetCellOverlay *object);
extern void UiObj_HideTree(MenuWidgetCellOverlay *treeCursor);
extern s32 Stub_ReturnZero(MenuWidgetCellOverlay *p, u32 v);
extern void MenuWidget_StepCellOverlayPosition(MenuWidgetCellOverlay *cellOverlay);

s32 MenuWidget_HandleCellOverlayMessage(MenuWidgetCellOverlay *window, u32 *message)
{
    MenuWidgetLifecycleFlags *lifecycleFlags = &window->widget.lifecycleFlags;
    switch (message[0]) {
    case 1: {
        u32 *initArgs = (u32 *)message[1];
        u32 layoutResource;
        UiLayoutHeader *layoutRect;
        window->widget.kind = MENU_WIDGET_KIND_CELL_OVERLAY;
        layoutResource = *initArgs;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->widget.object.elementStorage, layoutResource, 9, window);
        }
        window->widget.lifecycleWord = 0;
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        if (window != 0) {
            window->widget.object.renderDepthBase = 0xa7f8;
        }
        break;
    }
    case 5:
        lifecycleFlags->ready = 1;
        break;
    case 8:
        MenuWidget_StepCellOverlayPosition(window);
        if (lifecycleFlags->closeRequested) {
            UiObj_HideTree(window);
            lifecycleFlags->closeRequested = 0;
        }
        break;
    case 6:
        lifecycleFlags->closed = 1;
        if (lifecycleFlags->destroyWhenClosed) {
            UiObj_Destroy(window);
        }
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
