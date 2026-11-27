#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off

extern void Graphics_ConvertIndexedPixelData(u8 *, u8 *, s32, s32, u8, u8, u32);

void Graphics_ConvertIndexedImageToTiles(u8 *dst, u8 *src, s32 a, s32 b, u8 w, u8 h, u8 pal)
{
    s32 r4;
    u8 tw;
    s32 ry;
    u8 v;
    s32 cy;
    u8 th;
    u8 s1c;
    u8 *d24;
    u8 *s20;
    u8 r5;
    u8 r6;
    u8 *r7;
    u8 *r8;
    tw = w >> 3;
    th = h >> 3;
    v = 0x10;
    s1c = (a << 5) + 0x20;
    ry = 0;
    goto c1;
b1:
    v = v << 1;
    ry++;
c1:
    if (ry < b - 2) goto b1;
    r5 = s1c >> 3;
    r6 = v >> 3;
    ry = 0;
    goto c2;
b2:
    d24 = dst + ry * (s1c * tw);
    s20 = src + ry * (v * tw);
    cy = 0;
    goto c3;
b3:
    r7 = d24 + s1c * cy;
    r8 = s20 + r6 * cy;
    r4 = 0;
    goto c4;
b4:
    Graphics_ConvertIndexedPixelData(r7 + r5 * r4, r8 + r4 * (r6 * tw), a, b, r5, r6, pal);
    r4++;
c4:
    if (r4 < 8) goto b4;
    cy++;
c3:
    if (cy < tw) goto b3;
    ry++;
c2:
    if (ry < th) goto b2;
}
