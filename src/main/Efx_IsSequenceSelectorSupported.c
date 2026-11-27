#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct N {
    u32 w0;
    u32 w4;
    struct P *w8;
    u32 pad[7];
} N;

typedef struct {
    N t[16];
} G;

typedef struct S {
    u8 pad[0x16];
    u8 lo : 4;
    u8 hi : 4;
} S;

typedef struct P {
    u8 pad0[0x1d0];
    struct T *t;
    u8 pad1d4[0x1c];
    u8 b1f0;
} P;

typedef struct T {
    u8 pad[0x20];
    S *s[1];
} T;

typedef struct {
    u32 pad[2];
    P *p;
} R;

extern G gEfxPoolEntryAndLoadStatePrefix;
extern R *EfxCommon_FindHandleEntry(u32);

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

u32 Efx_IsSequenceSelectorSupported(s32 kind, u32 h, u32 lim)
{
    P *p;

    switch (kind) {
    case 0:
        p = EfxCommon_FindHandleEntry(h)->p;
        break;
    case 1:
    case 3:
        p = find(h)->w8;
        break;
    }
    return lim <= p->t->s[p->b1f0]->hi;
}
