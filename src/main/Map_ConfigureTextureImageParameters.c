#include "types.h"
#pragma opt_propagation off
typedef struct { u16 h0, h2; u8 b4; u8 b5; u8 pad[2]; u32 f8; } P;
extern u32 gMapTextureWidthCodes[];
extern u32 gMapTextureHeightCodes[];
extern u32 gMapTextureFormatMap[];
void Map_ConfigureTextureImageParameters(u32 *out, P *p, u32 base)
{
    u32 a = 0;
    u32 b = 0;
    u32 i = 0;
    u32 v;
    u32 c = 1;
    v = (u32)(u16)p->h0 << 13 >> 16;
    goto c1;
l1:
    if (v & 1) {
        a = gMapTextureWidthCodes[i];
        goto d1;
    }
    v = (v << 15) >> 16;
    i++;
c1:
    if (i < 8) goto l1;
d1:
    v = (u32)(u16)p->h2 << 13 >> 16;
    i = 0;
    goto c2;
l2:
    if (v & 1) {
        b = gMapTextureHeightCodes[i];
        goto d2;
    }
    v = (v << 15) >> 16;
    i++;
c2:
    if (i < 8) goto l2;
d2:
    i = p->b4;
    if (i != 4) c = 0;
    if (out != 0) {
        out[3] = gMapTextureFormatMap[i];
        out[5] = a;
        out[6] = b;
        out[9] = c;
        out[10] = base + p->f8;
    } else {
        u32 m = gMapTextureFormatMap[i];
        u32 ad = base + p->f8;
        *(vu32 *)0x040004a8 = (ad >> 3) | (m << 26) | 0x40000000 | (a << 20) | (b << 23) | (c << 29);
    }
}
