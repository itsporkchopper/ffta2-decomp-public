#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off

typedef struct {
    u16 f0;
    u16 n;
    u32 pad;
    u16 *ids;
    u8 *flags;
} E;

typedef struct {
    u16 n;
    u16 pad;
    E e[1];
} P;

void ItemSelect_SetItemFlags(P *p, u32 id, u32 mask, u32 set)
{
    s32 j;
    s32 z;
    u32 w;
    E *b;
    E *e;
    s32 i;

    if (p == 0) return;
    b = p->e;
    z = 0;
    i = z;
    goto c1;
b1:
    j = z;
    e = &b[i];
    goto c2;
b2:
    w = e->ids[j];
    if (w == id) {
        if (set != 0) {
            e->flags[j] |= mask;
        } else {
            e->flags[j] &= ~mask;
        }
        return;
    }
    j++;
c2:
    if (j < ((volatile E *)e)->n) goto b2;
    i++;
c1:
    if (i < ((volatile P *)p)->n) goto b1;
}
