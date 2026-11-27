#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct P {
    u8 pad[0x21e];
    s16 h21e;
    s16 h220;
    s16 h222;
    u8 pad224[4];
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
extern struct {
    u8 pad[0x14];
    u32 w14;
} gEfxPoolSharedMagicResourceHandle;
extern struct {
    u8 pad[0x80];
    u32 w80;
} gEfxPoolResourceHeapOverrideIds;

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

void Efx_GetCurrentResourcePositionOffset(s16 *a, s16 *b, s16 *c)
{
    N *n;

    if (gEfxPoolResourceHeapOverrideIds.w80 != 1 && gEfxPoolResourceHeapOverrideIds.w80 != 3) {
        return;
    }
    n = find(gEfxPoolSharedMagicResourceHandle.w14);
    if (a != 0) {
        *a = n->w8->h21e;
    }
    if (b != 0) {
        *b = n->w8->h220;
    }
    if (c != 0) {
        *c = n->w8->h222;
    }
}
