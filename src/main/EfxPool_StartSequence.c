#pragma opt_propagation off
#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct N {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 pad[2];
    u16 h14;
    u8 b16;
    u8 b17;
    struct N *next;
    struct N *prev;
    u32 pad2[2];
} N;

typedef struct {
    N t[16];
} G;

extern G gEfxPoolEntryAndLoadStatePrefix;
extern s32 Efx_StartInstanceSequence(u32, s32);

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

BOOL EfxPool_StartSequence(u32 h, s32 k)
{
    N *n;

    if (k <= 0) {
        return 0;
    }
    if (k >= 11) {
        return 0;
    }
    n = find(h);
    if (n == 0) {
        return 0;
    }
    if (n->w8 == 0) {
        return 0;
    }
    { s32 fl; fl = Efx_StartInstanceSequence(n->w8, k) == 0 ? 0 : (fl = 0, 1); return fl; }
}
