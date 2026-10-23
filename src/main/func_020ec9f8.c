#include "types.h"
extern const u8 data_0211b198[];
extern s32 func_020031a0(s32, s32);
u8 func_020ec9f8(s32 a, s32 b)
{
    u32 r = (u16)(func_020031a0(b, a) + 0x800);
    return data_0211b198[r >> 12];
}
