#include "types.h"
extern s32 func_02095660(s32, s32, u32, u32);
extern void func_020956f4(void);
s32 func_0209cdc0(u32 *o, u8 *p)
{
    s32 r = func_02095660((s16)(p[2] | (p[3] << 8)), (s16)(p[4] | (p[5] << 8)), p[6], p[7]);
    if (r != 0x10)
        o[7] = (u32)func_020956f4;
    return r;
}
