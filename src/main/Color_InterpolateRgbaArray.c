#include "types.h"
#pragma opt_propagation off
void Color_InterpolateRgbaArray(u8 *a, u8 *b, u8 *o, s32 n, s32 w) {
    s32 r, g, bl, al, i;
    u32 iw;
    u8 ab;
    i = 0;
    iw = 0x1000 - w;
    goto cond;
    body:
        r = a[0] * w;
        r = (b[0] * (s32)iw + r) >> 12;
        g = a[1] * w;
        g = (b[1] * (s32)iw + g) >> 12;
        bl = a[2] * w;
        bl = (b[2] * (s32)iw + bl) >> 12;
        al = a[3] * w;
        ab = b[3];
        al = (ab * (s32)iw + al) >> 12;
        if (r > 0x1f) r = 0x1f;
        if (g > 0x1f) g = 0x1f;
        if (bl > 0x1f) bl = 0x1f;
        if (al > 0x1f) al = 0x1f;
        o[0] = r; o[1] = g; o[2] = bl; o[3] = al;
        i++; a += 4; b += 4; o += 4;
    cond: if (i < n) goto body;
}
