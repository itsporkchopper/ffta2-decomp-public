#include "types.h"
extern u8 *func_02041624(u32, u32);
u32 func_020ee974(u8 *p)
{
    u8 *q = *(u8 **)(p + 0x1c);
    return *(u32 *)(func_02041624(*(u32 *)(q + 0x6b8), 0x54) + 0x10);
}
