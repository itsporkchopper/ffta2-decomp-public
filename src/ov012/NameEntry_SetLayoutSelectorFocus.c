#include "types.h"

extern void NameEntry_UpdateLayoutSelectorVisuals(u8 *);

void NameEntry_SetLayoutSelectorFocus(u8 *o, s32 i)
{
    if (i >= 3) return;
    *(s32 *)(o + 0x88) = i;
    NameEntry_UpdateLayoutSelectorVisuals(o);
}
