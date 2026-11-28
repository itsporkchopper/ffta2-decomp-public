#include "types.h"

typedef struct { u8 pad[0x87]; u8 visibleRowCount; u8 visibleColumnCount; u8 pad2[3]; s32 focusedRow; s32 focusedColumn; s32 focusedCellIndex; s32 inputBlocked : 1; u32 keyboardListAddress; u32 parentWindowAddress; } NameEntryKeyboardInputWindowPrefixView;
typedef struct { s32 messageId; s32 sourceGroupAndDirection; u32 packedKeyboardFocus; } NameEntryKeyboardFocusNavigationMessage;

extern u32 Pad_GetPressed(void);
extern u32 Pad_GetRepeat(void);
extern u32 Pad_GetHeld(void);
extern u32 Touch_GetFlags(void);
extern s32 UiObj_CallHandler(u32, NameEntryKeyboardFocusNavigationMessage *);
extern void UiList_HandleInput(u32, u32, u32, u32, u32);

void NameEntry_ProcessKeyboardInput(NameEntryKeyboardInputWindowPrefixView *keyboardWindow) {
    u32 pressedKeys = Pad_GetPressed();
    u32 repeatKeys = Pad_GetRepeat();
    NameEntryKeyboardFocusNavigationMessage focusNavigationMessage;
    u32 keyboardListAddress;
    u32 pressedKeysForListInput, repeatKeysForListInput, heldKeysForListInput;
    if (keyboardWindow->inputBlocked != 0) return;
    if (keyboardWindow->focusedCellIndex == -1) return;
    if (keyboardWindow->focusedColumn == 0) {
        if (pressedKeys & 0x20) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0x20000;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindowAddress, &focusNavigationMessage) != 0) return;
        }
    } else if (keyboardWindow->focusedColumn == keyboardWindow->visibleColumnCount - 1) {
        if (repeatKeys & 0x10) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0x30000;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindowAddress, &focusNavigationMessage) != 0) return;
        }
    }
    if (keyboardWindow->focusedRow == 0) {
        if (repeatKeys & 0x40) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindowAddress, &focusNavigationMessage) != 0) return;
        }
    } else if (keyboardWindow->focusedRow == keyboardWindow->visibleRowCount - 1) {
        if (repeatKeys & 0x80) {
            focusNavigationMessage.messageId = 0x14;
            focusNavigationMessage.sourceGroupAndDirection = 0x10000;
            focusNavigationMessage.packedKeyboardFocus = keyboardWindow->focusedRow | (keyboardWindow->focusedColumn << 16);
            if (UiObj_CallHandler(keyboardWindow->parentWindowAddress, &focusNavigationMessage) != 0) return;
        }
    }
    keyboardListAddress = keyboardWindow->keyboardListAddress;
    pressedKeysForListInput = Pad_GetPressed();
    repeatKeysForListInput = Pad_GetRepeat();
    heldKeysForListInput = Pad_GetHeld();
    UiList_HandleInput(keyboardListAddress, pressedKeysForListInput, repeatKeysForListInput, heldKeysForListInput, Touch_GetFlags());
}
