#include "types.h"

extern void NameEntry_UpdateLayoutSelectorVisuals(u8 *);

void NameEntry_SetLayoutSelectorFocus(u8 *layoutSelector, s32 layoutIndex)
{
    if (layoutIndex >= 3) return;
    *(s32 *)(layoutSelector + 0x88) = layoutIndex;
    NameEntry_UpdateLayoutSelectorVisuals(layoutSelector);
}
