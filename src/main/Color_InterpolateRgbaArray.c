#include "types.h"
#pragma opt_propagation off
void Color_InterpolateRgbaArray(u8 *rgbaA, u8 *rgbaB, u8 *rgbaOut, s32 n, s32 weightA) {
    s32 r, g, bl, al, i;
    u32 weightB;
    u8 ab;
    i = 0;
    weightB = 0x1000 - weightA;
    goto cond;
    body:
        r = rgbaA[0] * weightA;
        r = (rgbaB[0] * (s32)weightB + r) >> 12;
        g = rgbaA[1] * weightA;
        g = (rgbaB[1] * (s32)weightB + g) >> 12;
        bl = rgbaA[2] * weightA;
        bl = (rgbaB[2] * (s32)weightB + bl) >> 12;
        al = rgbaA[3] * weightA;
        ab = rgbaB[3];
        al = (ab * (s32)weightB + al) >> 12;
        if (r > 0x1f) r = 0x1f;
        if (g > 0x1f) g = 0x1f;
        if (bl > 0x1f) bl = 0x1f;
        if (al > 0x1f) al = 0x1f;
        rgbaOut[0] = r; rgbaOut[1] = g; rgbaOut[2] = bl; rgbaOut[3] = al;
        i++; rgbaA += 4; rgbaB += 4; rgbaOut += 4;
    cond: if (i < n) goto body;
}
