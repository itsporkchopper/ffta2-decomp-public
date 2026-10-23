#include "types.h"

typedef struct O {
    u32 f0;
    struct O *parent;
    struct O *child[4];
    u8 count;
    u8 idx;
    u8 pad1a[0x78 - 0x1a];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
    u32 b3 : 1;
    u32 b4 : 1;
    u32 b5 : 1;
    u32 b6 : 1;
    u32 b7 : 1;
    u32 pad8 : 2;
    u32 busy : 1;
    u32 id : 8;
    u32 rest : 13;
} O;

extern void func_020b1954(O *o);

void func_020b20d0(O *p, O *c)
{
    if (c == 0) {
        return;
    }
    if (c->b0 != 0) {
        return;
    }
    if (p != 0 && p->count < 4) {
        p->child[p->count] = c;
        p->count++;
        p->b4 = 1;
    }
    c->parent = p;
    c->b0 = 1;
    c->b3 = 1;
    if (p == 0) {
        func_020b1954(c);
    }
}
