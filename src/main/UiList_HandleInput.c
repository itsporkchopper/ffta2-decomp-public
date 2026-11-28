#include "types.h"

typedef struct UiListInputView {
    u8 pad0[0x7c];
    u8 *rowRenderObject;
    u8 pad1[0x1e];
    s16 columnCount;
    s16 itemCount;
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
    u8 pad2[0x0a];
    u16 confirmKeyMask;
    u16 cancelKeyMask;
    u8 pad3[0x0c];
    s32 b0 : 4;
    s32 b4 : 1;
    s32 b5 : 1;
    s32 rest : 26;
} UiListInputView;

extern s32 UiList_UpdateNavigation(UiListInputView *listWidget, u16 *keyMask, s32 navigationKeys, s32 b, u16 touchInputBits);
extern s32 UiList_UpdateScrollOffset(UiListInputView *listWidget, s32 a, s32 b);
extern void UiElements_ClearTextUploadMarks(void *elementStorage);
extern s32 UiList_SendIndexedControlEvent(UiListInputView *listWidget, s32 eventCode);
extern void UiList_PlayActionSound(UiListInputView *listWidget, s32 actionCode);

s32 UiList_HandleInput(UiListInputView *list, u16 keyMask, s32 navigationKeys, s32 b, u16 touchInputBits)
{
    s32 itemIndex;
    s32 itemLimit;
    u8 *rowRenderObject;

    if (list == 0) {
        return 1;
    }
    if (!list->b4 || !list->b5) {
        return 1;
    }
    if (UiList_UpdateNavigation(list, &keyMask, navigationKeys, b, touchInputBits) != 0) {
        s32 offsetChanged = UiList_UpdateScrollOffset(list, 0, 0);
        if (offsetChanged != 0 && list != 0 && (rowRenderObject = list->rowRenderObject) != 0) {
            UiElements_ClearTextUploadMarks(rowRenderObject + 0x24);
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
