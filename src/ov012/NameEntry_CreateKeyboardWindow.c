#include "types.h"

extern void NameEntry_HandleKeyboardWindowMessage(void);
extern void UiObj_Create(u32, u32, void *, void *);

void NameEntry_CreateKeyboardWindow(u8 nameEntryMode, u8 gridLayout, u8 gridVariant, u32 initialFocusRow, u32 initialFocusColumn, u32 layoutResourceAddress, u32 parentWindowAddress)
{
    struct {
        u8 nameEntryMode;
        u8 gridLayout;
        u8 gridVariant;
        u32 initialFocusRow;
        u32 initialFocusColumn;
        u32 layoutResourceAddress;
        u32 parentWindowAddress;
        u32 pad;
        void *initArguments;
        u32 pad2;
    } keyboardCreationStorage;
    keyboardCreationStorage.nameEntryMode = nameEntryMode;
    keyboardCreationStorage.gridLayout = gridLayout;
    keyboardCreationStorage.gridVariant = gridVariant;
    keyboardCreationStorage.initialFocusRow = initialFocusRow;
    keyboardCreationStorage.initialFocusColumn = initialFocusColumn;
    keyboardCreationStorage.layoutResourceAddress = layoutResourceAddress;
    keyboardCreationStorage.parentWindowAddress = parentWindowAddress;
    keyboardCreationStorage.initArguments = &keyboardCreationStorage;
    UiObj_Create(0, 0xb4, NameEntry_HandleKeyboardWindowMessage, &keyboardCreationStorage.pad);
}
