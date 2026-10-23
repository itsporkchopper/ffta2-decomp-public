#include "types.h"

u8 *func_020e5f40(u8 *o)
{
    if (o == 0) return 0;
    if (o[0x80] != 0x80) return 0;
    return o + 0xac;
}
