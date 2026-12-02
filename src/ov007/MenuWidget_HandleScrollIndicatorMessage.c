#include "menu_widget_kinds.h"

extern UiLayoutHeader *UiElements_BuildFromLayout(void *storageArg, u32 resourceArg, u32 layoutId, MenuWidgetScrollIndicator *parentObject);
extern UiElement *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiObj_SetRect(MenuWidgetScrollIndicator *object, s32 x, s32 y, u32 width, u32 height);
extern void UiObj_ShowTree(MenuWidgetScrollIndicator *treeCursor);
extern void UiObj_Destroy(MenuWidgetScrollIndicator *object);
extern void UiObj_HideTree(MenuWidgetScrollIndicator *treeCursor);
extern s32 Stub_ReturnZero(MenuWidgetScrollIndicator *p, u32 v);
extern u16 gMenuWidgetLayout6HiddenElementIds[];

#pragma opt_strength_reduction off
s32 MenuWidget_HandleScrollIndicatorMessage(MenuWidgetScrollIndicator *object, u32 *message)
{
    MenuWidgetLifecycleFlags *lifecycleFlags = &object->widget.lifecycleFlags;
    switch (message[0]) {
    case 1: {
        u32 *initArgs = (u32 *)message[1];
        u32 resourceArg;
        u16 *hiddenElementIds;
        u32 i;
        UiLayoutHeader *layoutRect;
        object->widget.kind = MENU_WIDGET_KIND_SCROLL_INDICATOR;
        resourceArg = *initArgs;
        if (object == 0) {
            layoutRect = 0;
        } else {
            layoutRect = UiElements_BuildFromLayout(&object->widget.object.elementStorage, resourceArg, 6, object);
        }
        i = 0;
        hiddenElementIds = gMenuWidgetLayout6HiddenElementIds;
        goto cond;
    body:
        UiElement_FindById(&object->widget.object.elementStorage, hiddenElementIds[i])->visible = 0;
        i++;
    cond:
        if (i < 4) goto body;
        object->widget.lifecycleWord = 0;
        UiObj_SetRect(object, layoutRect->originX, layoutRect->originY, layoutRect->width, layoutRect->height);
        UiObj_ShowTree(object);
        break;
    }
    case 5:
        lifecycleFlags->ready = 1;
        break;
    case 8:
        if (lifecycleFlags->closeRequested) {
            UiObj_HideTree(object);
            lifecycleFlags->closeRequested = 0;
        }
        break;
    case 6:
        lifecycleFlags->closed = 1;
        if (lifecycleFlags->destroyWhenClosed) {
            UiObj_Destroy(object);
        }
        break;
    default:
        return Stub_ReturnZero(object, 0);
    }
    return 0;
}
