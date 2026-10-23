#include "types.h"
extern s32 func_020966f0(u32);
extern void func_020941b8(void);
s32 func_0209d7e0(u32 *o, u8 *p)
{
    u8 f = 0;
    if (p[2] != 0) f |= 0x40;
    if (func_020966f0(f) != 0) {
        o[7] = (u32)func_020941b8;
        return 0x15;
    }
    return 0x10;
}
