#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u16 id; u8 pad; s8 n; } E;
extern E *Inventory_GetEntryArrayForItem(u32 a, s32 *n);
E *Inventory_GetOwnedEquipmentEntryByOrdinal(s32 k)
{
    s32 n;
    E *p = Inventory_GetEntryArrayForItem(0, &n);
    s32 i;
    s32 c;
    i = c = 0;
    goto cond;
body:
    if (p->id != 0) {
        if (p->n > 0) {
            if (k == c) return p;
            c++;
        }
    }
    i++;
    p++;
cond:
    if (i < n) goto body;
    return 0;
}
