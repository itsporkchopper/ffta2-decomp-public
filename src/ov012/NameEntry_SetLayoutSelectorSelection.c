#include "name_entry.h"

extern void NameEntry_UpdateLayoutSelectorVisuals(NameEntryLayoutSelectorWindow *);
extern void NameEntry_SetLayoutSelectorFocus(NameEntryLayoutSelectorWindow *, s32);
extern void UiObj_CallHandler(NameEntryWindow *, s32 *);

void NameEntry_SetLayoutSelectorSelection(NameEntryLayoutSelectorWindow *layoutSelectorWindow, u32 layoutIndex)
{
    s32 message[3];
    if (layoutIndex >= NAME_ENTRY_LAYOUT_COUNT) return;
    if (layoutIndex == layoutSelectorWindow->selectedLayoutIndex) return;
    layoutSelectorWindow->selectedLayoutIndex = layoutIndex;
    NameEntry_UpdateLayoutSelectorVisuals(layoutSelectorWindow);
    if (layoutSelectorWindow->focusedLayoutIndex == -1) return;
    NameEntry_SetLayoutSelectorFocus(layoutSelectorWindow, layoutIndex);
    message[0] = 0x13;
    message[1] = 1;
    message[2] = layoutSelectorWindow->focusedLayoutIndex;
    UiObj_CallHandler(layoutSelectorWindow->parentWindow, message);
}
