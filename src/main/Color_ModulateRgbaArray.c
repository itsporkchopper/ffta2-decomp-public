#include "types.h"
void Color_ModulateRgbaArray(u8 *rgbaSource, u8 *rgbaMultiplier, u8 *rgbaOut, s32 n) {
    s32 i;
    i = 0;
    goto cond;
    body: {
        s32 r = (rgbaSource[0] * rgbaMultiplier[0]) >> 4;
        s32 g = (rgbaSource[1] * rgbaMultiplier[1]) >> 4;
        s32 bl = (rgbaSource[2] * rgbaMultiplier[2]) >> 4;
        s32 al = (rgbaSource[3] * rgbaMultiplier[3]) >> 4;
        if (r > 0x1f) r = 0x1f;
        if (g > 0x1f) g = 0x1f;
        if (bl > 0x1f) bl = 0x1f;
        if (al > 0x1f) al = 0x1f;
        rgbaOut[0] = r; rgbaOut[1] = g; rgbaOut[2] = bl; rgbaOut[3] = al;
        i++; rgbaSource += 4; rgbaOut += 4;
    }
    cond: if (i < n) goto body;
}
