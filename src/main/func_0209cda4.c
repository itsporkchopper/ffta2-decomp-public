#include "types.h"
extern void func_020941b8(void);
s32 func_0209cda4(u8 *o, u8 *p)
{
    *(u32 *)(o + 0x1c) = (u32)func_020941b8;
    o[0xc] = p[2];
    return 0x1e;
}
