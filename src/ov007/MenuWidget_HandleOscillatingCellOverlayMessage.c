#include "menu_widget_kinds.h"

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResource, u32 layoutId, MenuWidgetOscillatingCellOverlay *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void UiObj_SetRect(MenuWidgetOscillatingCellOverlay *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(MenuWidgetOscillatingCellOverlay *treeCursor);
extern void UiObj_SetDrawPriority(MenuWidgetOscillatingCellOverlay *object, u32 drawPriority);
extern void UiObj_Destroy(MenuWidgetOscillatingCellOverlay *object);
extern void UiObj_HideTree(MenuWidgetOscillatingCellOverlay *treeCursor);
extern s32 Stub_ReturnZero(MenuWidgetOscillatingCellOverlay *p, u32 v);
extern void MenuWidget_UpdateCellOverlayOscillation(MenuWidgetOscillatingCellOverlay *cellOverlay);
extern void MenuWidget_StepOscillatingCellOverlayPosition(MenuWidgetOscillatingCellOverlay *cellOverlay);

s32 MenuWidget_HandleOscillatingCellOverlayMessage(MenuWidgetOscillatingCellOverlay *window, u32 *message)
{
    MenuWidgetLifecycleFlags *lifecycleFlags = &window->widget.lifecycleFlags;
    switch (message[0]) {
    case 1: {
        u32 *initArgs = (u32 *)message[1];
        u32 layoutResource;
        UiLayoutHeader *layoutRect;
        UiElement *oscillatingElement;
        window->widget.kind = MENU_WIDGET_KIND_OSCILLATING_CELL_OVERLAY;
        layoutResource = *initArgs;
        if (window == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&window->widget.object.elementStorage, layoutResource, 8, window);
        }
        MI_CpuFill8(&window->elementBaseX, 0, 6);
        oscillatingElement = UiElement_FindById(&window->widget.object.elementStorage, 0);
        window->elementBaseX = oscillatingElement->x;
        window->elementBaseY = oscillatingElement->y;
        window->widget.lifecycleWord = 0;
        UiObj_SetRect(window, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(window);
        UiObj_SetDrawPriority(window, 0x63);
        if (window != 0) {
            window->widget.object.renderDepthBase = 0x4e20;
        }
        break;
    }
    case 5:
        lifecycleFlags->ready = 1;
        break;
    case 8:
        MenuWidget_UpdateCellOverlayOscillation(window);
        MenuWidget_StepOscillatingCellOverlayPosition(window);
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
