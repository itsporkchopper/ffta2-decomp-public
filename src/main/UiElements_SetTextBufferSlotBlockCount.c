#include "types.h"

void UiElements_SetTextBufferSlotBlockCount(u8 *p, u8 textBufferSlotBlockCount)
{
    p[0x13] = textBufferSlotBlockCount;
}
