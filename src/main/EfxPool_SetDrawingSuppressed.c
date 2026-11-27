#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct P {
    u8 pad[0x228];
    u32 w228;
} P;

typedef struct N {
    u32 w0;
    u32 w4;
    P *w8;
    u32 pad[7];
} N;

typedef struct {
    N t[16];
} G;

extern G gEfxPoolEntryAndLoadStatePrefix;

static inline N *find(u32 w)
{
    N *n;
    H *h = (H *)&w;
    if (h->idx >= 16) {
        n = 0;
    } else {
        n = &gEfxPoolEntryAndLoadStatePrefix.t[h->idx];
        if (n->w0 != w) {
            n = 0;
        }
    }
    return n;
}

void EfxPool_SetDrawingSuppressed(u32 h, s32 on)
{
    N *n = find(h);

    if (on == 0) {
        n->w8->w228 &= ~0x80;
    } else {
        n->w8->w228 |= 0x80;
    }
}
