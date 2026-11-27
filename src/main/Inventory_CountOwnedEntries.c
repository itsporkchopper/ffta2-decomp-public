#include "types.h"
typedef struct { u16 id; u8 pad; s8 n; } E;
extern E *Inventory_GetEntryArray(void);
s32 Inventory_CountOwnedEntries(void)
{
    E *p = Inventory_GetEntryArray();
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
    if (i < 0x27b) goto body;
    return c;
}
