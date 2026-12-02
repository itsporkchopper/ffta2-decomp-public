#include "ui_list.h"

extern s32 UiList_UpdateNavigation(UiList *listWidget, u16 *keyMask, s32 navigationKeys, s32 flag, u16 touchInputBits);
extern s32 UiList_UpdateScrollOffset(UiList *listWidget, s32 a, s32 b);
extern void UiElements_ClearTextUploadMarks(void *elementStorage);
extern s32 UiList_SendIndexedControlEvent(UiList *listWidget, s32 eventCode);
extern void UiList_PlayActionSound(UiList *listWidget, s32 actionCode);

s32 UiList_HandleInput(UiList *list, u16 keyMask, s32 navigationKeys, s32 b, u16 touchInputBits)
{
    s32 itemIndex;
    s32 itemLimit;
    UiObj *renderObject;

    if (list == 0) {
        return 1;
    }
    if (!list->hitTestEnabled || !list->inputEnabled) {
        return 1;
    }
    if (UiList_UpdateNavigation(list, &keyMask, navigationKeys, b, touchInputBits) != 0) {
        s32 offsetChanged = UiList_UpdateScrollOffset(list, 0, 0);
        if (offsetChanged != 0 && list != 0 && (renderObject = list->renderObject) != 0) {
            UiElements_ClearTextUploadMarks(&renderObject->elementStorage);
        }
        UiList_SendIndexedControlEvent(list, 0x8000);
        UiList_PlayActionSound(list, 3);
        return 1;
    }
    if (keyMask & list->confirmKeyMask) {
        if (list == 0) {
            itemIndex = 0;
        } else {
            itemIndex = list->columnCount * (list->scrollRow + list->cursorRow) + (list->scrollColumn + list->cursorColumn);
        }
        itemLimit = list != 0 ? list->itemCount : 0;
        if (itemIndex < itemLimit) {
            if (UiList_SendIndexedControlEvent(list, 0x8001) == 0) {
                UiList_PlayActionSound(list, 0);
            } else {
                UiList_PlayActionSound(list, 2);
            }
            return 1;
        }
    } else if (keyMask & list->cancelKeyMask) {
        UiList_SendIndexedControlEvent(list, 0x8002);
        UiList_PlayActionSound(list, 1);
        return 1;
    }
    return 0;
}
