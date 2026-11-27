#include "types.h"
void Color_ModulateRgbaArray(u8 *a, u8 *b, u8 *o, s32 n) {
    s32 i;
    i = 0;
    goto cond;
    body: {
        s32 r = (a[0] * b[0]) >> 4;
        s32 g = (a[1] * b[1]) >> 4;
        s32 bl = (a[2] * b[2]) >> 4;
        s32 al = (a[3] * b[3]) >> 4;
        if (r > 0x1f) r = 0x1f;
        if (g > 0x1f) g = 0x1f;
        if (bl > 0x1f) bl = 0x1f;
        if (al > 0x1f) al = 0x1f;
        o[0] = r; o[1] = g; o[2] = bl; o[3] = al;
        i++; a += 4; o += 4;
    }
    cond: if (i < n) goto body;
}
