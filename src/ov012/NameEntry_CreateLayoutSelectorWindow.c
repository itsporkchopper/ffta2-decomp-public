#include "types.h"

extern void NameEntry_HandleLayoutSelectorMessage(void);
extern void UiObj_Create(u32, u32, void *, void *);

void NameEntry_CreateLayoutSelectorWindow(u8 nameEntryMode, u8 selectedLayoutIndex, u32 initialFocusIndex, u32 layoutResourceAddress, u32 parentWindowAddress)
{
    struct {
        u8 nameEntryMode;
        u8 selectedLayoutIndex;
        u32 initialFocusIndex;
        u32 layoutResourceAddress;
        u32 parentWindowAddress;
        u32 pad;
        void *initArguments;
        u32 pad2;
    } layoutSelectorCreationStorage;
    layoutSelectorCreationStorage.nameEntryMode = nameEntryMode;
    layoutSelectorCreationStorage.selectedLayoutIndex = selectedLayoutIndex;
    layoutSelectorCreationStorage.initialFocusIndex = initialFocusIndex;
    layoutSelectorCreationStorage.layoutResourceAddress = layoutResourceAddress;
    layoutSelectorCreationStorage.parentWindowAddress = parentWindowAddress;
    layoutSelectorCreationStorage.initArguments = &layoutSelectorCreationStorage;
    UiObj_Create(0, 0x94, NameEntry_HandleLayoutSelectorMessage, &layoutSelectorCreationStorage.pad);
}
