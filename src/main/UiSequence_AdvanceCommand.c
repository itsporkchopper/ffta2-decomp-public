#include "types.h"

BOOL UiSequence_AdvanceCommand(u8 *o)
{
    u32 n;
    u32 i;
    if (*(u8 **)(o + 0x9c) == 0) return 1;
    n = o[0xa0];
    if (n == 0) return 1;
    i = o[0xa2];
    if (i == n) return 1;
    o[0xa2] = i + 1;
    *(u32 *)(o + 0xa8) &= ~8;
    return o[0xa2] == o[0xa0];
}
