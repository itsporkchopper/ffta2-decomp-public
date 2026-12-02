#include "pad.h"
#include "menu_widget_kinds.h"
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, u32 x, u32 y, u32 flagMask);
extern u32 HitRects_HasOtherHitAt(void *selfHitRects, u32 x, u32 y);
extern void UiObj_SendControlEvent(void *receiver, u32 eventCode, u32 eventValue);
extern void UiList_SetScrollAndSelection(UiList *list, u32 scrollIndex, u32 selectionIndex, u32 notifySelectionChange);
extern void MenuWidget_SetAttachedTextRowVisibility(MenuWidgetContentLists *window, u32 visibilityInput);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void UiList_HandleInput(void *list, u32 pressedKeys, u32 repeatKeys, u32 heldKeys, u32 touchFlags);

void MenuWidget_HandleListFocusInput(MenuWidgetContentLists *window) {
    u32 r4, repeatKeys, r6, r7;
    MenuWidgetTextRow *attachedTextRow;
    s32 selectionIndex;
    s32 selectedItemIndex;
    u8 touchX, touchY;
    if (window == 0) {
        return;
    }
    if (window->contentMode != 1) {
        return;
    }
    r4 = Pad_GetPressed();
    repeatKeys = Pad_GetRepeat();
    r6 = Touch_GetFlags();
    if (window->previewList == 0) {
        return;
    }
    attachedTextRow = window->attachedTextRow;
    if (attachedTextRow != 0) {
        r7 = 0;
        if (window->viewFlags.textRowVisibilityRequest) {
            if (r6 != 0 && Touch_GetPos(&touchX, &touchY) != 0) {
                if (r6 & 5) {
                    selectionIndex = HitRects_FindAt(window->previewList->hitRects, touchX, touchY, 1);
                    if (selectionIndex != -1) {
                        r7 = 1;
                        window->previewList->selectionChangedLatch = 1;
                        goto L164;
                    }
                } else if (r6 & 2) {
                    if (HitRects_HasOtherHitAt(attachedTextRow->hitRects, touchX, touchY) == 0) {
                        if (HitRects_FindAt(attachedTextRow->hitRects, touchX, touchY, 8) != -1) {
                            if (!window->viewFlags.suppressAttachedRowTouchConfirm) {
                                r4 = 1;
                            }
                        }
                    }
                    window->viewFlags.suppressAttachedRowTouchConfirm = 0;
                }
            }
            if (r4 & 1) {
                window->viewFlags.suppressAttachedRowTouchConfirm = 0;
                window->resultCode = 1;
                return;
            }
            selectionIndex = 0;
            if (r4 & 2) {
                window->viewFlags.suppressAttachedRowTouchConfirm = 0;
                UiObj_SendControlEvent(window, 0x8002, selectionIndex);
                return;
            }
            if (repeatKeys & 0x40) {
                r7 = 1;
                selectionIndex = window->previewCount - 1;
            } else if (r4 & 0x80) {
                r7 = 1;
            }
        L164:
            if (r7) {
                window->viewFlags.attachedRowHideOnSelectionPending = 0;
                UiList_SetScrollAndSelection(window->previewList, 0, selectionIndex, 1);
            }
        } else {
            if (r6 != 0 && Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_FindAt(attachedTextRow->hitRects, touchX, touchY, 8) != -1) {
                    r7 = 1;
                }
                if (r6 & 2) {
                    window->viewFlags.suppressAttachedRowTouchConfirm = 0;
                }
            }
            if (window->previewList == 0) {
                selectedItemIndex = 0;
            } else {
                UiList *listSelection = window->previewList;
                selectedItemIndex = listSelection->columnCount * (listSelection->scrollRow + listSelection->cursorRow) + (listSelection->scrollColumn + listSelection->cursorColumn);
            }
            if (selectedItemIndex == 0) {
                if (r4 & 0x40) {
                    r7 = 1;
                }
            }
            if (selectedItemIndex == window->previewCount - 1) {
                if (repeatKeys & 0x80) {
                    r7 = 1;
                }
            }
            if (r7) {
                window->resultCode = 6;
            }
        }
        if (r7) {
            window->viewFlags.suppressAttachedRowTouchConfirm = 1;
            MenuWidget_SetAttachedTextRowVisibility(window, window->viewFlags.textRowVisibilityRequest == 0);
            Sound_PlayMenuEffect(8);
            return;
        }
    }
    r7 = (u32)window->previewList;
    r6 = Pad_GetPressed();
    repeatKeys = Pad_GetRepeat();
    r4 = Pad_GetHeld();
    UiList_HandleInput((void *)r7, r6, repeatKeys, r4, Touch_GetFlags());
}
