#include "types.h"

extern void NameEntry_UpdateActionVisuals(u8 *);

void NameEntry_SetActionVisualVariant(u8 *o, u32 i)
{
    if (i >= 2) return;
    if (i == o[0x85]) return;
    o[0x85] = i;
    NameEntry_UpdateActionVisuals(o);
}
