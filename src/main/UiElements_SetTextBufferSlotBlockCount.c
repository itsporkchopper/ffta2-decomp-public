#include "types.h"

void UiElements_SetTextBufferSlotBlockCount(u8 *p, u8 v)
{
    p[0x13] = v;
}
