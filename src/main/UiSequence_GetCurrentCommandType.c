#include "types.h"

u32 UiSequence_GetCurrentCommandType(u8 *o)
{
    u8 *s;
    u32 n;
    u32 i;
    if (o == 0) return 0;
    s = *(u8 **)(o + 0x9c);
    if (s == 0) return 0;
    n = o[0xa0];
    if (n == 0) return 0;
    i = o[0xa2];
    if (i == n) return 0;
    return s[i * 8];
}
