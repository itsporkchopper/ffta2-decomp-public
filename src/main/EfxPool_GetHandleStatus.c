#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct O {
    u8 pad[0x1ed];
    u8 b1ed;
    u8 pad2[0x1f2 - 0x1ee];
    u16 h1f2;
} O;

typedef struct N {
    u32 w0;
    u32 w4;
    O *o;
    u32 pad[2];
    u16 h14;
    u8 b16 : 4;
    u8 b16h : 4;
    u8 b17;
    struct N *next;
    struct N *prev;
    u32 pad2[2];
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

u32 EfxPool_GetHandleStatus(u32 h)
{
    N *n;
    O *o;

    n = find(h);
    if (n == 0) {
        return 0;
    }
    switch (n->b16) {
    case 0:
        return 0;
    case 2:
    case 3:
    case 4:
    case 8:
        return 1;
    case 5:
        return 2;
    case 7:
        return 5;
    }
    o = n->o;
    if (o == 0) {
        return 0;
    }
    if ((((u32)o->h1f2 << 23) >> 31) == 0) {
        return 1;
    }
    switch (o->b1ed) {
    case 0:
        return 4;
    case 1:
        return 3;
    case 2:
        return 3;
    case 3:
        return 5;
    case 4:
        return 4;
    case 5:
        return 4;
    case 6:
        return 4;
    }
    return 1;
}
