#include "types.h"

u32 NameEntry_GetTextSlotCount(u8 *o)
{
    return o[0x85];
}
