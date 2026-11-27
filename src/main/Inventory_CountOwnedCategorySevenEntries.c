#include "types.h"
#pragma opt_loop_invariants off
typedef struct { u16 id; u8 pad; s8 n; } E;
extern E *Inventory_GetEntryArrayForItem(u32 a, s32 *n);
s32 Inventory_CountOwnedCategorySevenEntries(void)
{
    s32 n;
    E *p = Inventory_GetEntryArrayForItem(0x19c, &n);
    s32 i;
    s32 c;
    i = c = 0;
    goto cond;
body:
    if (p->id != 0) {
        if (p->n > 0) c++;
    }
    i++;
    p++;
cond:
    if (i < n) goto body;
    return c;
}
