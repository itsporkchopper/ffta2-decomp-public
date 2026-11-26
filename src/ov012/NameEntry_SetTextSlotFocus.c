#include "types.h"

void NameEntry_SetTextSlotFocus(u8 *textSlots, s32 slotIndex)
{
    if (slotIndex >= textSlots[0x86]) return;
    *(s32 *)(textSlots + 0x88) = slotIndex;
    if (slotIndex >= 0) textSlots[0x87] = slotIndex;
}
