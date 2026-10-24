#pragma opt_propagation off
#include "types.h"

typedef struct Q {
    u8 pad[0x100];
    u8 b100;
} Q;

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

extern G data_02128068;
extern void func_020275a0(struct A *);

u32 func_02025338(O *o)
{
    N *n;
    N *nx;
    Q *p;
    u32 off;

    if (o->b1f4 != 0) {
        o->b1f4 = o->b1f4 - 1;
        return 0;
    }
    n = data_02128068.first;
    goto cond;
body:
    nx = n->next;
    if (n->o == o) {
        if (o->b1f1 != o->b1ef) {
            off = 0xf1;
            p = (Q *)((u8 *)o + off);
            goto lc;
lb:
            p->b100++;
lc:
            if (o->b1f1 != o->b1ef) goto lb;
        }
        func_020275a0(n->w4);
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
        n->o = 0;
        data_02128068.free = n;
    }
    n = nx;
cond:
    if (n != 0) goto body;
    return 1;
}
