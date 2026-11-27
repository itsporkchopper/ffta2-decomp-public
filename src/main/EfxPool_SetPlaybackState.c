#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct P {
    u8 pad[0x1ed];
    u8 b1ed;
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

void EfxPool_SetPlaybackState(u32 h, u8 v)
{
    P *p = find(h)->w8;

    u32 x = p->b1ed;

    if (x != 0 && x != 1) goto end;
    p->b1ed = v;
end:
    return;
}
