#include "types.h"

typedef struct NameEntryTextSlotElementAccess {
    u8 pad0[8];
    u32 pad8 : 22;
    u32 visible : 1;
    u32 padb : 9;
    u8 pad1[0x1c - 0xc];
    u32 w1c;
    u32 encodedText;
} NameEntryTextSlotElementAccess;

typedef struct NameEntryTextSlotPrepareAccess {
    u8 pad0[0x85];
    u8 textSlotCount;
    u8 listSlotCount;
    u8 textCursorIndex;
    s32 focusedSlotIndex;
    s32 inputBlocked : 1;
    s32 slotTextRefreshPending : 1;
    s32 fpad : 30;
    u16 textSlots[1];
} NameEntryTextSlotPrepareAccess;

extern NameEntryTextSlotElementAccess *UiElement_FindById(void *, u32);
extern void UiText_SetString(NameEntryTextSlotElementAccess *, void *, u32);

s32 NameEntry_PrepareTextSlotRow(NameEntryTextSlotPrepareAccess *textSlots, void *rowElements, s32 unused, s32 slotIndex)
{
    u32 cursorIndicatorVisible;
    void *slotText;
    NameEntryTextSlotElementAccess *textElement;
    cursorIndicatorVisible = 0;
    if (!textSlots->inputBlocked && slotIndex == textSlots->textCursorIndex) cursorIndicatorVisible = 1;
    UiElement_FindById(rowElements, 1)->visible = cursorIndicatorVisible;
    if (textSlots->focusedSlotIndex != textSlots->textCursorIndex) cursorIndicatorVisible = 0;
    UiElement_FindById(rowElements, 2)->visible = cursorIndicatorVisible;
    textElement = UiElement_FindById(rowElements, 0);
    if (slotIndex < textSlots->textSlotCount) {
        slotText = &textSlots->textSlots[slotIndex];
    } else {
        slotText = 0;
    }
    if (textSlots->slotTextRefreshPending) {
        UiText_SetString(textElement, slotText, 0);
        if (slotIndex == textSlots->listSlotCount - 1) textSlots->slotTextRefreshPending = 0;
    } else {
        textElement->encodedText = (u32)slotText;
        textElement->w1c = 0;
    }
    return 1;
}
