#include "types.h"

extern void func_02085b60(u8 *, u8 *, s32, s32, u8, u8, u32);

void func_02085c0c(u8 *dst, u8 *src, s32 a, s32 b, u8 w, u8 h, u32 pal)
{
    u8 tw = w >> 3;
    u8 th = h >> 3;
    u8 s1c = (a << 5) + 0x20;
    u8 v = 0x10;
    s32 k;
    u8 r5;
    u8 r6;
    s32 ry;
    s32 cy;
    s32 r4;
    for (k = 0; k < b - 2; k++) {
        v = v << 1;
    }
    r5 = s1c >> 3;
    r6 = v >> 3;
    for (ry = 0; ry < th; ry++) {
        for (cy = 0; cy < tw; cy++) {
            for (r4 = 0; r4 < 8; r4++) {
                func_02085b60(dst + ry * (s1c * tw) + s1c * cy + r5 * r4, src + ry * (v * tw) + r6 * cy + r4 * (r6 * tw), a, b, r5, r6, pal);
            }
        }
    }
}
