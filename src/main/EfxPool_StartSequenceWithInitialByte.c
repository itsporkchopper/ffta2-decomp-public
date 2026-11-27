#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct N {
    u32 w0;
    u32 w4;
    u8 *w8;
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
    N *first;
    N *last;
    N *free;
} G;

extern G gEfxPoolEntryAndLoadStatePrefix;
extern u32 EfxPool_StartSequence(u32, u32);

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

u32 EfxPool_StartSequenceWithInitialByte(u32 h, u8 c)
{
    N *n;

    n = find(h);
    if (n == 0) {
        return 0;
    }
    if (n->w8 == 0) {
        return 0;
    }
    n->w8[0x10] = c;
    n->w8[0x1ef] = 1;
    return EfxPool_StartSequence(h, 1);
}
