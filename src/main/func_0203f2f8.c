#include "types.h"

void func_0203f2f8(u8 *o, s32 f)
{
    *(u32 *)(o + 0x144) &= ~0x10000;
    if (f != 0) {
        *(u32 *)(o + 0x144) |= 0x10000;
    }
}
