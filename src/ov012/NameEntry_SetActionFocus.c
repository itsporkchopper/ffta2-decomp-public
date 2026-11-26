#include "types.h"

extern void NameEntry_UpdateActionVisuals(u8 *);

void NameEntry_SetActionFocus(u8 *o, s32 i)
{
    if (i >= 2) return;
    *(s32 *)(o + 0x88) = i;
    NameEntry_UpdateActionVisuals(o);
}
