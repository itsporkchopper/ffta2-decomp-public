#include "types.h"

void func_ov004_02135a80(u16 *a, u16 *b, u16 *out, u32 w, s32 n)
{
    u32 iw = 0x100 - w;
    s32 i = 0;
    s32 cnt = n / 2;
    u32 m = 0x1f;
    goto cond;
body:
    {
        u32 vb = *b++;
        u32 va = *a++;
        u32 r, g, bl, t, vb2, va2;
        i++;
        r = ((vb & 0x1f) * w + (va & 0x1f) * iw) >> 8;
        va2 = (va << 11) >> 16;
        if (r > 0x1f) r = m;
        vb2 = (vb << 11) >> 16;
        t = (vb & 0x8000) | r;
        g = ((vb2 & 0x1f) * w + (va2 & 0x1f) * iw) >> 8;
        bl = (((vb2 >> 5) & 0x1f) * w + ((va2 >> 5) & 0x1f) * iw) >> 8;
        if (g > 0x1f) g = 0x1f;
        t |= g << 5;
        if (bl > 0x1f) bl = 0x1f;
        *out++ = t | (bl << 10);
    }
cond:
    if (i < cnt) goto body;
}
