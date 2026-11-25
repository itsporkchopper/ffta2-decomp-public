#include "types.h"

void NameEntry_SetTextSlotFocus(u8 *o, s32 i)
{
    if (i >= o[0x86]) return;
    *(s32 *)(o + 0x88) = i;
    if (i >= 0) o[0x87] = i;
}
