#include "types.h"
void func_ov004_02136d24(u16 *base, s32 x, s32 y, s32 tile, s32 pal)
{
    s32 t, idx, pl; u16 *p;
    t = tile * 4 + 0x300;
    pl = pal << 12;
    idx = x + y * 32;
    base[idx] = t | pl;
    p = base + idx;
    p[1] = (t + 1) | pl;
    p[0x20] = (t + 2) | pl;
    p[0x21] = (t + 3) | pl;
}
