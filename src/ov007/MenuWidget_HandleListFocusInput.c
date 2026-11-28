#include "types.h"
typedef struct {
    u8 pad[0x8c];
    u32 hitRectSetAddress;
    u8 pad2[0xc4 - 0x90];
    u32 fc4;
} MenuWidgetListFocusHitRectView;
typedef struct {
    u8 pad[0x84];
    u8 contentMode;
    u8 resultCode;
    u8 pad2[0x2ec - 0x86];
    u32 f0 : 1;
    u32 f1 : 1;
    s32 textRowVisibilityRequest : 1;
    u32 f3 : 1;
    u32 attachedRowHideOnSelectionPending : 1;
    s32 f5 : 1;
    u32 f6 : 1;
    u8 pad3[0x309 - 0x2f0];
    u8 previewCount;
    u8 pad4[0x3f0 - 0x30a];
    u8 *previewListState;
    u8 *p3f4;
    u8 *p3f8;
    u8 *attachedTextRow;
} MenuWidgetListFocusWindowView;
typedef struct {
    u8 pad[0x9e];
    s16 columnCount;
    u8 pad2[2];
    s16 cursorColumn;
    s16 cursorRow;
    s16 scrollRow;
    s16 scrollColumn;
} MenuWidgetListFocusSelectionView;
extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern u32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern s32 HitRects_FindAt(void *hitRects, u32 x, u32 y, u32 flagMask);
extern u32 HitRects_HasOtherHitAt(void *selfHitRects, u32 x, u32 y);
extern void UiObj_SendControlEvent(void *receiver, u32 eventCode, u32 eventValue);
extern void UiList_SetScrollAndSelection(void *list, u32 scrollIndex, u32 selectionIndex, u32 notifySelectionChange);
extern void MenuWidget_SetAttachedTextRowVisibility(void *window, u32 visibilityInput);
extern void Sound_PlayMenuEffect(u32 effectId);
extern void UiList_HandleInput(void *list, u32 pressedKeys, u32 repeatKeys, u32 heldKeys, u32 touchFlags);

void MenuWidget_HandleListFocusInput(MenuWidgetListFocusWindowView *window) {
    u32 r4, repeatKeys, r6, r7;
    u8 *attachedTextRow;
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
    if (window->previewListState == 0) {
        return;
    }
    attachedTextRow = window->attachedTextRow;
    if (attachedTextRow != 0) {
        r7 = 0;
        if (window->textRowVisibilityRequest) {
            if (r6 != 0 && Touch_GetPos(&touchX, &touchY) != 0) {
                if (r6 & 5) {
                    selectionIndex = HitRects_FindAt(((MenuWidgetListFocusHitRectView *)window->previewListState)->hitRectSetAddress, touchX, touchY, 1);
                    if (selectionIndex != -1) {
                        r7 = 1;
                        ((MenuWidgetListFocusHitRectView *)window->previewListState)->fc4 |= 0x100;
                        goto L164;
                    }
                } else if (r6 & 2) {
                    if (HitRects_HasOtherHitAt(attachedTextRow + 0x84, touchX, touchY) == 0) {
                        if (HitRects_FindAt(attachedTextRow + 0x84, touchX, touchY, 8) != -1) {
                            if (!window->f5) {
                                r4 = 1;
                            }
                        }
                    }
                    window->f5 = 0;
                }
            }
            if (r4 & 1) {
                window->f5 = 0;
                window->resultCode = 1;
                return;
            }
            selectionIndex = 0;
            if (r4 & 2) {
                window->f5 = 0;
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
                window->attachedRowHideOnSelectionPending = 0;
                UiList_SetScrollAndSelection(window->previewListState, 0, selectionIndex, 1);
            }
        } else {
            if (r6 != 0 && Touch_GetPos(&touchX, &touchY) != 0) {
                if (HitRects_FindAt(attachedTextRow + 0x84, touchX, touchY, 8) != -1) {
                    r7 = 1;
                }
                if (r6 & 2) {
                    window->f5 = 0;
                }
            }
            if (window->previewListState == 0) {
                selectedItemIndex = 0;
            } else {
                MenuWidgetListFocusSelectionView *listSelection = (MenuWidgetListFocusSelectionView *)window->previewListState;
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
            window->f5 = 1;
            MenuWidget_SetAttachedTextRowVisibility(window, window->textRowVisibilityRequest == 0);
            Sound_PlayMenuEffect(8);
            return;
        }
    }
    r7 = (u32)window->previewListState;
    r6 = Pad_GetPressed();
    repeatKeys = Pad_GetRepeat();
    r4 = Pad_GetHeld();
    UiList_HandleInput((void *)r7, r6, repeatKeys, r4, Touch_GetFlags());
}
