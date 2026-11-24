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
    N *first;
    N *last;
    N *free;
} G;

extern G data_02128068;
extern s32 EfxPool_TryReleaseEntry(N *);

static inline N *find(u32 w)
{
    N *n;
    H *h = (H *)&w;
    if (h->idx >= 16) {
        n = 0;
    } else {
        n = &data_02128068.t[h->idx];
        if (n->w0 != w) {
            n = 0;
        }
    }
    return n;
}

u32 EfxPool_RequestRelease(u32 h)
{
    N *n;

    if (h == 0) {
        return 0;
    }
    n = find(h);
    if (n == 0) {
        return 0;
    }
    if (EfxPool_TryReleaseEntry(n) == 1) {
        if (n->prev != 0) {
            n->prev->next = n->next;
        } else {
            data_02128068.first = n->next;
        }
        if (n->next != 0) {
            n->next->prev = n->prev;
        } else {
            data_02128068.last = n->prev;
        }
        n->prev = 0;
        n->next = data_02128068.free;
        if (data_02128068.free != 0) {
            data_02128068.free->prev = n;
        }
        n->w0 &= 0xf000003f;
        n->w8 = 0;
        data_02128068.free = n;
    }
    return 1;
}
