#include "types.h"

static inline u32 ch(s32 a, s32 b, s32 k)
{
    u8 t = (a * b) / 31;
    return (u8)((t * k) / 31);
}

u16 func_020b0654(s32 c1, s32 k, s32 c2)
{
    u32 g = ch((u8)((c1 & 0x3e0) >> 5), (c2 & 0x3e0) >> 5, k);
    u32 b = ch((u8)((c1 & 0x7c00) >> 10), (c2 & 0x7c00) >> 10, k);
    u32 r = ch((s16)(c1 & 0x1f), (s16)(c2 & 0x1f), k);
    return r | (g << 5) | (b << 10);
}
