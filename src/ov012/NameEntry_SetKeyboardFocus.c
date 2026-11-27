#include "types.h"

typedef struct { u8 pad[0x87]; u8 rowCount; u8 columnCount; u8 pad2[3]; s32 focusedRow; s32 focusedColumn; s32 focusedCellIndex; s32 f98; u32 listWindow; } NameEntryKeyboardFocusAccess;

extern void UiList_SetScrollAndSelection(u32, s32, s32, s32);

void NameEntry_SetKeyboardFocus(NameEntryKeyboardFocusAccess *keyboard, s32 row, s32 column) {
    if (row == -1 || column == -1) {
        keyboard->focusedRow = -1;
        keyboard->focusedColumn = -1;
        keyboard->focusedCellIndex = -1;
        return;
    }
    if (row < -1) return;
    if (row >= keyboard->rowCount) return;
    if (column < -1) return;
    if (column >= keyboard->columnCount) return;
    keyboard->focusedRow = row;
    keyboard->focusedColumn = column;
    keyboard->focusedCellIndex = row * keyboard->columnCount + column;
    UiList_SetScrollAndSelection(keyboard->listWindow, 0, keyboard->focusedCellIndex, 0);
}
