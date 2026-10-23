#include "types.h"
void func_02036454(u8 *a, u8 *b, u8 *o, s32 n, s32 w) {
    s32 i;
    s32 iw = 0x1000 - w;
    i = 0;
    goto cond;
    body: {
        s32 r = (b[0] * iw + a[0] * w) >> 12;
        s32 g = (b[1] * iw + a[1] * w) >> 12;
        s32 bl = (b[2] * iw + a[2] * w) >> 12;
        s32 al = (b[3] * iw + a[3] * w) >> 12;
        if (r > 0x1f) r = 0x1f;
        if (g > 0x1f) g = 0x1f;
        if (bl > 0x1f) bl = 0x1f;
        if (al > 0x1f) al = 0x1f;
        o[0] = r; o[1] = g; o[2] = bl; o[3] = al;
        i++; a += 4; b += 4; o += 4;
    }
    cond: if (i < n) goto body;
}
