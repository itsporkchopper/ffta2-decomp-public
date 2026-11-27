#pragma optimization_level 3
#include "types.h"

typedef struct O {
    u8 pad[0x1ef];
    u8 b1ef;
    u8 pad2;
    u8 b1f1;
    u8 pad3[2];
    u8 b1f4;
} O;

struct A;

typedef struct N {
    u32 w0;
    struct A *w4;
    O *o;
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
extern void Efx_ReleaseResourceGroup(struct A *);

u32 EfxPool_TryReleaseInstance(O *o)
{
    N *n;
    N *nx;

    if (o->b1f4 != 0) {
        o->b1f4 = o->b1f4 - 1;
        return 0;
    }
    n = gEfxPoolEntryAndLoadStatePrefix.first;
    goto cond;
body:
    nx = n->next;
    if (n->o == o) {
        if (o->b1f1 != o->b1ef) {
            goto lc;
lb:
            o->b1f1++;
lc:
            if (o->b1f1 != o->b1ef) goto lb;
        }
        Efx_ReleaseResourceGroup(n->w4);
        if (n->prev != 0) {
            n->prev->next = n->next;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.first = n->next;
        }
        if (n->next != 0) {
            n->next->prev = n->prev;
        } else {
            gEfxPoolEntryAndLoadStatePrefix.last = n->prev;
        }
        n->prev = 0;
        n->next = gEfxPoolEntryAndLoadStatePrefix.free;
        if (gEfxPoolEntryAndLoadStatePrefix.free != 0) {
            gEfxPoolEntryAndLoadStatePrefix.free->prev = n;
        }
        n->w0 &= 0xf000003f;
        n->o = 0;
        gEfxPoolEntryAndLoadStatePrefix.free = n;
    }
    n = nx;
cond:
    if (n != 0) goto body;
    return 1;
}
