#include "types.h"
void func_ov004_02136d24(u16 *base, s32 x, s32 y, s32 tile, s32 pal)
{
    s32 t = tile * 4 + 0x300;
    s32 idx = x + y * 32;
    u16 *p = base + idx;
    p[0] = t | (pal << 12);
    p[1] = (t + 1) | (pal << 12);
    p[0x20] = (t + 2) | (pal << 12);
    p[0x21] = (t + 3) | (pal << 12);
}
