#include "types.h"

void func_020406a4(u8 *a, u32 mask, u32 val)
{
    *(u32 *)(a + 0x10) = (*(u32 *)(a + 0x10) & ~mask) | val;
}
