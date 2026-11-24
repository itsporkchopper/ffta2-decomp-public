#include "types.h"
extern u32 func_0209179c(u32);
extern void SndPlayer_FadeVolume(u32, u32, u32);
s32 func_0209d1f0(u32 *o, u8 *p)
{
    u32 r = func_0209179c(1);
    if (r == 0) return 0x10;
    o[2] = p[2] | (p[3] << 8);
    SndPlayer_FadeVolume(r, o[2], p[4]);
    return 0x12;
}
