#include "types.h"
extern struct { u8 pad[0x14]; u8 *f14; } data_0212e4b0;
extern s32 func_020835a4();
s32 func_020845a0(s32 i)
{
    u32 off = i << 3;
    return func_020835a4(0x1f, off, data_0212e4b0.f14 + off, 8);
}
