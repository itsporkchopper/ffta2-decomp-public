#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u16 id; s8 b2; s8 b3; } E;
extern E *func_020f1234(u32, s32 *);
E *Inventory_FindEntry(u32 a)
{
    s32 n;
    E *p;
    s32 i;
    if (a > 0x27a) a = 0x27a;
    if (a == 0) return 0;
    p = func_020f1234(a, &n);
    if (p == 0) return 0;
    i = 0;
    goto c;
b:  if (p->id != 0) {
        if (p->id == a) return p;
    }
    i++;
    p++;
c:  if (i < n) goto b;
    return 0;
}
