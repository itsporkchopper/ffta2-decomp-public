#include "name_entry.h"

extern void NameEntry_UpdateLayoutSelectorVisuals(NameEntryLayoutSelectorWindow *);

void NameEntry_SetLayoutSelectorFocus(NameEntryLayoutSelectorWindow *layoutSelector, s32 layoutIndex)
{
    if (layoutIndex >= NAME_ENTRY_LAYOUT_COUNT) return;
    layoutSelector->focusedLayoutIndex = layoutIndex;
    NameEntry_UpdateLayoutSelectorVisuals(layoutSelector);
}
