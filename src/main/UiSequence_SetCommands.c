#include "types.h"

void UiSequence_SetCommands(u8 *o, u32 p, u8 n)
{
    *(u32 *)(o + 0x9c) = p;
    o[0xa0] = n;
}
