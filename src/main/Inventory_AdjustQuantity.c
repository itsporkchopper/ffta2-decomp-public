#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
typedef struct { u16 id; s8 b2; s8 b3; } E;
extern E *func_020f1234(u32, s32 *);
extern void func_020f12a4(u32);
s32 Inventory_AdjustQuantity(u32 a, s32 d)
{
    s32 n;
    E *p;
    E *q;
    s32 i;
    s32 r;
    s32 v;
    r = 0;
    if (d == 0) return r;
    if (a > 0x27a) a = 0x27a;
    if (a == 0) return 0;
    p = func_020f1234(a, &n);
    if (p == 0) return 0;
    q = p;
    i = 0;
    goto c1;
b1: if (q->id != 0) {
        if (q->id == a) { r = 1; goto e1; }
    }
    i++;
    q++;
c1: if (i < n) goto b1;
e1: if (r == 0) {
        if (d > 0) {
            q = p;
            i = 0;
            goto c2;
b2:         if (q->id == 0) { r = 1; goto e2; }
            i++;
            q++;
c2:         if (i < n) goto b2;
        }
    }
e2: if (r == 0) return 0;
    q->id = a;
    v = q->b3 + d;
    if (d > 0) {
        if (v > 99) { r = v - 99; v = 99; } else r = 0;
    } else {
        if (v < 0) { r = v; v = 0; } else r = 0;
    }
    q->b3 = v;
    if (q->b3 <= 0) func_020f12a4(q->id);
    return r;
}
