#include "types.h"

typedef struct C {
    u32 h[5];
    u32 lo;
    u32 hi;
    s32 fill;
    u32 w[16];
} C;

extern void (*gDgtHash2ProcessorAndTestVectors)(C *, u32 *, u32);
extern void MIi_CpuClear32(u32, void *, u32);

void DGT_Hash2GetDigest(C *c, u8 *out)
{
    u32 *w = c->w;
    s32 i;
    s32 n = c->fill;
    u8 *b;
    u32 t;

    i = n >> 2;
    if ((n & 3) == 0) {
        w[i] = 0;
    }
    b = (u8 *)c->w;
    b[n] = 0x80;
    n++;
    while (n & 3) {
        b[n] = 0;
        n++;
    }
    i++;
    if (c->fill >= 0x38) {
        while (i < 16) {
            w[i] = 0;
            i++;
        }
        gDgtHash2ProcessorAndTestVectors(c, w, 0x40);
        i = 0;
    }
    while (i < 14) {
        w[i] = 0;
        i++;
    }
    t = c->lo;
    b[0x3f] = t;
    b[0x3e] = t >> 8;
    b[0x3d] = t >> 16;
    b[0x3c] = t >> 24;
    t = c->hi;
    b[0x3b] = t;
    b[0x3a] = t >> 8;
    b[0x39] = t >> 16;
    b[0x38] = t >> 24;
    gDgtHash2ProcessorAndTestVectors(c, w, 0x40);
    t = c->h[0];
    out[0] = t >> 24;
    out[1] = t >> 16;
    out[2] = t >> 8;
    out[3] = t;
    t = c->h[1];
    out[4] = t >> 24;
    out[5] = t >> 16;
    out[6] = t >> 8;
    out[7] = t;
    t = c->h[2];
    out[8] = t >> 24;
    out[9] = t >> 16;
    out[10] = t >> 8;
    out[11] = t;
    t = c->h[3];
    out[12] = t >> 24;
    out[13] = t >> 16;
    out[14] = t >> 8;
    out[15] = t;
    t = c->h[4];
    out[16] = t >> 24;
    out[17] = t >> 16;
    out[18] = t >> 8;
    out[19] = t;
    c->fill = 0;
    MIi_CpuClear32(0, &c, 4);
}
