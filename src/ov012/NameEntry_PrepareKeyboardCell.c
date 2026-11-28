#include "types.h"

typedef struct { u8 pad[8]; u32 lo : 8; u32 mid : 14; u32 visible : 1; } NameEntryKeyboardCellElementAccess;
typedef struct { u8 pad[0x85]; u8 gridLayout; u8 gridVariant; u8 pad2[0x3]; u16 keyboardCellCount; u8 pad3[0x8]; s32 focusedCellIndex; s32 inputBlocked : 1; s32 cellMessageRefreshPending : 1; } NameEntryKeyboardCellPrepareAccess;
typedef struct { u16 a[8]; } Row;

extern Row (gNameEntryFirstKeyboardLayoutMessageBases)[];
extern NameEntryKeyboardCellElementAccess *UiElement_FindById(u8 *, s32);
extern void UiText_SetMessage(NameEntryKeyboardCellElementAccess *, u32, s32);
extern void Msg_GetString(u32, u8 *, u8 *);

s32 NameEntry_PrepareKeyboardCell(NameEntryKeyboardCellPrepareAccess *self, u8 *cellElements, s32 unused, s32 cellIndex) {
    s32 indicatorVisible;
    NameEntryKeyboardCellElementAccess *cellElement;
    u32 messageId;
    indicatorVisible = 0;
    if (self->inputBlocked != 0 || cellIndex != self->focusedCellIndex) indicatorVisible = 1;
    cellElement = UiElement_FindById(cellElements, 1);
    cellElement->visible = indicatorVisible;
    indicatorVisible = 0;
    if (self->inputBlocked == 0) indicatorVisible = cellIndex == self->focusedCellIndex;
    cellElement = UiElement_FindById(cellElements, 2);
    cellElement->visible = indicatorVisible;
    cellElement = UiElement_FindById(cellElements, 3);
    messageId = (u16)((u32)cellIndex + gNameEntryFirstKeyboardLayoutMessageBases[self->gridLayout].a[self->gridVariant]);
    if (self->cellMessageRefreshPending != 0) {
        UiText_SetMessage(cellElement, messageId, 0);
        if (cellIndex == self->keyboardCellCount - 1) self->cellMessageRefreshPending = 0;
    } else {
        Msg_GetString(messageId, (u8 *)cellElement + 0x20, (u8 *)cellElement + 0x1c);
    }
    return 1;
}
