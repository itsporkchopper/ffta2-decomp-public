#include "types.h"

u32 NameEntry_GetTextSlotCount(u8 *textSlots)
{
    return textSlots[0x85];
}
