#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u16 a, b; } E;
extern E *Inventory_GetEntryArrayForItem(u32 id, s32 *n);
void Inventory_MoveEntryToEntryPosition(E *a, E *b)
{
    E s;
    s32 n;
    s32 i;
    E *q;
    s32 i1;
    s32 i2;
    E *p;
    if (a == 0 || b == 0) return;
    p = Inventory_GetEntryArrayForItem(a->a, &n);
    i1 = -1;
    i2 = i1;
    q = p;
    i = 0;
    goto c0;
b0:
    {
        u32 id = q->a;
        if (id == b->a) i1 = i;
        if (id == a->a) i2 = i;
        q++;
        i++;
    }
c0:
    if (i < n) goto b0;
    if (i1 < 0 || i2 < 0) return;
    if (i1 == i2) return;
    if (i1 < i2) {
        i = i1;
        s = *b;
        goto c1;
    b1:
        {
            u32 off = (u32)i * 4;
            E *to = (E *)((u8 *)p + off);
            *to = to[1];
        }
        i++;
    c1:
        if (i < i2) goto b1;
        p[i2] = s;
    } else {
        i = i1;
        s = *b;
        goto c2;
    b2:
        {
            u32 off = (u32)i * 4;
            E *to = (E *)((u8 *)p + off);
            *to = to[-1];
        }
        i--;
    c2:
        if (i > i2) goto b2;
        p[i2] = s;
    }
}
