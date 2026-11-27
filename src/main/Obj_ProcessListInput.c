#include "types.h"
#pragma opt_lifetimes off

typedef u32 (*ListInputCallback)(void);
typedef struct { s32 a; u8 pad[0x10]; } E;
typedef struct {
    u8 pad0[0x19c];
    u8 *hitRectStorage;
    u32 pad1a0;
    s32 listStatusCode;
    u8 pad1a8[0x270 - 0x1a8];
    u32 w0 : 4;
    u32 isCurrent : 1;
    u32 w5 : 4;
    u32 confirmationSoundsSuppressed : 1;
    u32 cancellationSoundSuppressed : 1;
    u8 pad274[0x688 - 0x274];
    s32 scrollPixelsRemaining;
    u8 choiceCount;
    u8 visibleChoiceRowCount;
    u8 selectedChoice;
    u8 selectionRowWithinView;
    s32 rowScrollState;
    u8 pad694[4];
    u8 scrollbarEnabled;
    u8 scrollbarTrackHeight;
    u8 pad69a[0x79c - 0x69a];
    u8 a79c[0x84];
    ListInputCallback heldInputCallback;
    ListInputCallback pressedInputCallback;
    ListInputCallback repeatInputCallback;
    u16 confirmButtonMask;
    u16 cancelButtonMask;
    u16 lastChoiceKeyMask;
    u8 pad832[0x900 - 0x832];
    s16 touchSelectionRow;
    s16 touchConfirmationRow;
    u8 b904[2];
    u8 outsideTouchPending;
    u8 outsideTouchCancelDisabled;
} ListWindowInputView;

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *, u8 *);
extern s32 HitRects_FindAt(u8 *, u32, u32, u32);
extern s32 HitRects_HasOtherHitAt(u8 *, u32, u32);
extern s32 HitRects_FindFilteredIndexAt(u8 *, u32, u32, u32);
extern void Sound_PlayMenuEffect(u32);
extern void Obj_TranslateListRowsY(ListWindowInputView *, s32);
extern void Obj_RefreshListGlyphUploads(ListWindowInputView *);
extern s32 _s32_div_f(s32, s32);

void Obj_ProcessListInput(ListWindowInputView *window)
{
    /* decls */
    s16 scrollReferenceChoiceIndex;
    s32 visibleRowCount;
    s32 controlHitIndex;
    s32 thumbTrackHeight;
    u32 effectiveHeldButtons;
    s32 touchHitIndex;
    ListWindowInputView *listWindow = window;
    u32 effectivePressedButtons;
    u8 previousSelectionRowWithinView;
    s32 firstVisibleChoiceIndex;
    u8 choiceCountByte;
    u32 effectiveRepeatButtons;
    u16 thumbOffset;
    s32 r7;
    s32 r0;
    u8 touchCoordinatesYX[2];
    s32 thumbHeight;
    u8 *scrollbarHitStorage;
    s32 choiceCount;
    u8 firstVisibleChoiceIndexByte;
    u32 touchFlags;
    s32 nextPageFirstChoiceIndex;
    s32 thumbCenterOffset;

    /* enddecls */
    listWindow->listStatusCode = 3;
    switch (listWindow->rowScrollState) {
    case 0:
        goto top;
    case 1:
        goto c1;
    case 2:
        goto c2;
    default:
        return;
    }
top:
    if (listWindow->isCurrent == 0) return;
    effectivePressedButtons = listWindow->pressedInputCallback();
    touchFlags = Touch_GetFlags();
    if (listWindow->hitRectStorage != 0) {
        if (Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) {
            if (touchFlags & 5) {
                touchHitIndex = HitRects_FindAt(listWindow->hitRectStorage, touchCoordinatesYX[1], touchCoordinatesYX[0], 1);
                controlHitIndex = HitRects_FindAt(listWindow->hitRectStorage, touchCoordinatesYX[1], touchCoordinatesYX[0], 2);
                if (touchHitIndex != -1) {
                    listWindow->touchSelectionRow = touchHitIndex;
                    listWindow->outsideTouchPending = 0;
                }
                if (touchFlags & 4) {
                    if (touchHitIndex != -1 || controlHitIndex != -1 || HitRects_HasOtherHitAt(listWindow->hitRectStorage, touchCoordinatesYX[1], touchCoordinatesYX[0]) != 0) {
                        listWindow->outsideTouchPending = 0;
                    } else {
                        listWindow->outsideTouchPending = 1;
                    }
                }
                if (listWindow->selectionRowWithinView != listWindow->touchSelectionRow) {
                    if (listWindow->selectionRowWithinView > listWindow->touchSelectionRow) listWindow->listStatusCode = 0xa;
                    else listWindow->listStatusCode = 0xb;
                    listWindow->touchConfirmationRow = -1;
                    effectivePressedButtons = 0;
                    Sound_PlayMenuEffect(8);
                }
            } else if (touchFlags & 2) {
                r0 = HitRects_FindAt(listWindow->hitRectStorage, touchCoordinatesYX[1], touchCoordinatesYX[0], 1);
                if (r0 == -1) {
                    if (listWindow->outsideTouchPending != 0) {
                        if (listWindow->outsideTouchCancelDisabled == 0) {
                            effectivePressedButtons = listWindow->cancelButtonMask & 2;
                        }
                    }
                } else if (r0 == listWindow->touchConfirmationRow) {
                    effectivePressedButtons = listWindow->confirmButtonMask;
                } else {
                    listWindow->touchSelectionRow = r0;
                    effectivePressedButtons = 0;
                    listWindow->touchConfirmationRow = listWindow->touchSelectionRow;
                }
            }
            listWindow->selectedChoice = listWindow->touchSelectionRow + (listWindow->selectedChoice - listWindow->selectionRowWithinView);
            listWindow->selectionRowWithinView = listWindow->touchSelectionRow;
        }
    }
    if (effectivePressedButtons & listWindow->confirmButtonMask) {
        listWindow->lastChoiceKeyMask = effectivePressedButtons;
        if (listWindow->a79c[listWindow->selectedChoice] & 1) {
            listWindow->listStatusCode = 8;
            if (listWindow->confirmationSoundsSuppressed) return;
            Sound_PlayMenuEffect(0xa);
            return;
        } else {
            listWindow->listStatusCode = 7;
            if (listWindow->confirmationSoundsSuppressed) return;
            Sound_PlayMenuEffect(1);
            return;
        }
    }
    if (effectivePressedButtons & listWindow->cancelButtonMask) {
        listWindow->lastChoiceKeyMask = effectivePressedButtons;
        listWindow->listStatusCode = 9;
        if (listWindow->cancellationSoundSuppressed) return;
        Sound_PlayMenuEffect(4);
        return;
    }
    effectiveRepeatButtons = listWindow->repeatInputCallback();
    if (listWindow->heldInputCallback != 0) {
        effectiveHeldButtons = listWindow->heldInputCallback();
        if (listWindow->scrollbarEnabled != 0 && (touchFlags & 0xc) && Touch_GetPos(&touchCoordinatesYX[1], &touchCoordinatesYX[0]) != 0) {
            scrollbarHitStorage = listWindow->hitRectStorage;
            touchHitIndex = HitRects_FindFilteredIndexAt(scrollbarHitStorage, touchCoordinatesYX[1], touchCoordinatesYX[0], 2);
            controlHitIndex = HitRects_FindAt(scrollbarHitStorage, touchCoordinatesYX[1], touchCoordinatesYX[0], 6);
            if (touchHitIndex != -1) listWindow->outsideTouchPending = 0;
            if (listWindow->scrollbarEnabled != 0 && touchHitIndex == 0) {
                r7 = listWindow->visibleChoiceRowCount;
                choiceCount = listWindow->choiceCount;
                thumbTrackHeight = listWindow->scrollbarTrackHeight - 0x18;
                thumbHeight = (r7 * thumbTrackHeight) / choiceCount;
                firstVisibleChoiceIndex = listWindow->selectedChoice - listWindow->selectionRowWithinView;
                if (firstVisibleChoiceIndex < choiceCount - r7) {
                    thumbOffset = (firstVisibleChoiceIndex * thumbTrackHeight) / choiceCount;
                } else {
                    thumbOffset = thumbTrackHeight - thumbHeight;
                }
                thumbCenterOffset = thumbOffset + thumbHeight / 2;
                r7 = (s32)(scrollbarHitStorage + 4);
                r7 = *(s32 *)(r7 + controlHitIndex * 20);
                if (touchCoordinatesYX[0] - r7 > thumbCenterOffset + thumbHeight / 2) {
                    effectiveHeldButtons = 0x400;
                    touchHitIndex = 2;
                } else if (touchCoordinatesYX[0] - r7 < thumbCenterOffset - thumbHeight / 2) {
                    effectiveHeldButtons = 0x400;
                    touchHitIndex = 1;
                }
            }

            if (touchFlags & 8) {
                if (touchHitIndex == 1) effectiveRepeatButtons = (u16)(effectiveRepeatButtons | 0x40);
                else if (touchHitIndex == 2) effectiveRepeatButtons = (u16)(effectiveRepeatButtons | 0x80);
            }
            if (touchFlags & 4) {
                if (touchHitIndex == 1) effectivePressedButtons = (u16)(effectivePressedButtons | 0x40);
                else if (touchHitIndex == 2) effectivePressedButtons = (u16)(effectivePressedButtons | 0x80);
            }
        }
    } else {
        effectiveHeldButtons = 0;
    }
    if ((effectiveHeldButtons & 0x400) && listWindow->scrollbarEnabled != 0) {
        previousSelectionRowWithinView = listWindow->selectionRowWithinView;
        scrollReferenceChoiceIndex = listWindow->selectedChoice;
        r0 = 0;
        firstVisibleChoiceIndexByte = scrollReferenceChoiceIndex - previousSelectionRowWithinView;
        if (effectiveRepeatButtons & 0x40) {
            if (firstVisibleChoiceIndexByte != 0) {
                if (firstVisibleChoiceIndexByte >= listWindow->visibleChoiceRowCount) listWindow->selectedChoice = scrollReferenceChoiceIndex - listWindow->visibleChoiceRowCount;
                else listWindow->selectedChoice = previousSelectionRowWithinView;
                r0 = 2;
            } else if (scrollReferenceChoiceIndex != 0) {
                listWindow->selectedChoice = r0;
                listWindow->selectionRowWithinView = r0;
                r0 = 1;
            } else if (effectivePressedButtons & 0x40) {
                r0 = 2;
                listWindow->selectedChoice = listWindow->choiceCount - 1;
                scrollReferenceChoiceIndex = scrollReferenceChoiceIndex + (listWindow->visibleChoiceRowCount - 1);
                listWindow->selectionRowWithinView = listWindow->visibleChoiceRowCount - 1;
            }
            if (r0 != 0) listWindow->listStatusCode = 0xa;
        } else if (effectiveRepeatButtons & 0x80) {
            visibleRowCount = listWindow->visibleChoiceRowCount;
            choiceCountByte = listWindow->choiceCount;
            nextPageFirstChoiceIndex = firstVisibleChoiceIndexByte + visibleRowCount;
            if (nextPageFirstChoiceIndex < choiceCountByte) {
                if (nextPageFirstChoiceIndex <= choiceCountByte - visibleRowCount) listWindow->selectedChoice = scrollReferenceChoiceIndex + visibleRowCount;
                else listWindow->selectedChoice = previousSelectionRowWithinView + (choiceCountByte - visibleRowCount);
                r0 = 2;
            } else if (scrollReferenceChoiceIndex != choiceCountByte - 1) {
                listWindow->selectedChoice = choiceCountByte - 1;
                listWindow->selectionRowWithinView = listWindow->visibleChoiceRowCount - 1;
                r0 = 1;
            } else if (effectivePressedButtons & 0x80) {
                listWindow->selectedChoice = r0;
                scrollReferenceChoiceIndex = scrollReferenceChoiceIndex - (listWindow->visibleChoiceRowCount - 1);
                listWindow->selectionRowWithinView = r0;
                r0 = 2;
            }
            if (r0 != 0) listWindow->listStatusCode = 0xb;
        }
        if (r0 == 0) return;
        if ((u32)r0 > 1) {
            Obj_TranslateListRowsY(listWindow, (s16)((scrollReferenceChoiceIndex - listWindow->selectedChoice) << 4));
            Obj_RefreshListGlyphUploads(listWindow);
        }
        listWindow->touchSelectionRow = listWindow->selectionRowWithinView;
        listWindow->touchConfirmationRow = listWindow->touchSelectionRow;
        Sound_PlayMenuEffect(8);
        return;
    }
    if (effectiveRepeatButtons & 0x40) {
        if (listWindow->selectedChoice != 0) {
            listWindow->selectedChoice = listWindow->selectedChoice - 1;
            Sound_PlayMenuEffect(8);
            if (listWindow->selectionRowWithinView != 0) {
                listWindow->selectionRowWithinView = listWindow->selectionRowWithinView - 1;
            } else {
                listWindow->scrollPixelsRemaining = 0x10;
                listWindow->rowScrollState = 2;
                Obj_RefreshListGlyphUploads(listWindow);
            }
            listWindow->touchSelectionRow = listWindow->selectionRowWithinView;
            listWindow->touchConfirmationRow = listWindow->touchSelectionRow;
            listWindow->listStatusCode = 0xa;
            return;
        }
        if ((effectivePressedButtons & 0x40) == 0) return;
        listWindow->selectedChoice = listWindow->choiceCount - 1;
        Sound_PlayMenuEffect(8);
        if (listWindow->visibleChoiceRowCount < listWindow->choiceCount) listWindow->selectionRowWithinView = listWindow->visibleChoiceRowCount - 1;
        else listWindow->selectionRowWithinView = listWindow->choiceCount - 1;
        if (listWindow->scrollbarEnabled != 0) {
            Obj_TranslateListRowsY(listWindow, (s16)(-((listWindow->choiceCount - listWindow->visibleChoiceRowCount) << 4)));
        }
        Obj_RefreshListGlyphUploads(listWindow);
        listWindow->touchSelectionRow = listWindow->selectionRowWithinView;
        listWindow->touchConfirmationRow = listWindow->touchSelectionRow;
        listWindow->listStatusCode = 0xa;
        return;
    }
    if (effectiveRepeatButtons & 0x80) {
        if (listWindow->selectedChoice < listWindow->choiceCount - 1) {
            listWindow->selectedChoice = listWindow->selectedChoice + 1;
            Sound_PlayMenuEffect(8);
            if (listWindow->selectionRowWithinView < listWindow->visibleChoiceRowCount - 1) {
                listWindow->selectionRowWithinView = listWindow->selectionRowWithinView + 1;
            } else {
                listWindow->scrollPixelsRemaining = 0x10;
                listWindow->rowScrollState = 1;
                Obj_RefreshListGlyphUploads(listWindow);
            }
            listWindow->touchSelectionRow = listWindow->selectionRowWithinView;
            listWindow->touchConfirmationRow = listWindow->touchSelectionRow;
            listWindow->listStatusCode = 0xb;
            return;
        }
        if ((effectivePressedButtons & 0x80) == 0) return;
        listWindow->selectedChoice = 0;
        Sound_PlayMenuEffect(8);
        listWindow->selectionRowWithinView = 0;
        if (listWindow->scrollbarEnabled != 0) {
            Obj_TranslateListRowsY(listWindow, (s16)((listWindow->choiceCount - listWindow->visibleChoiceRowCount) << 4));
        }
        Obj_RefreshListGlyphUploads(listWindow);
        listWindow->touchSelectionRow = listWindow->selectionRowWithinView;
        listWindow->touchConfirmationRow = listWindow->touchSelectionRow;
        listWindow->listStatusCode = 0xb;
        return;
    }
    if (effectiveRepeatButtons & 0x20) {
        listWindow->listStatusCode = 0xc;
        return;
    }
    if (effectiveRepeatButtons & 0x10) listWindow->listStatusCode = 0xd;
    return;
c1:
    Obj_TranslateListRowsY(listWindow, -4);
    listWindow->scrollPixelsRemaining = listWindow->scrollPixelsRemaining - 4;
    if (listWindow->scrollPixelsRemaining > 0) return;
    listWindow->rowScrollState = 0;
    goto top;
c2:
    Obj_TranslateListRowsY(listWindow, 4);
    listWindow->scrollPixelsRemaining = listWindow->scrollPixelsRemaining - 4;
    if (listWindow->scrollPixelsRemaining <= 0) {
        listWindow->rowScrollState = 0;
        goto top;
    }
}
