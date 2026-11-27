#include "types.h"
typedef struct { u16 id; u8 pad; s8 n; } E;
extern E *Inventory_GetEntryArray(void);
s32 Inventory_HasOwnedEquipment(void)
{
    E *p = Inventory_GetEntryArray();
    s32 i = 0;
    goto cond;
body:
    if (p->id != 0) {
        if (p->n > 0) {
            if (p->id >= 1 && p->id <= 0x19b) return 1;
        }
    }
    i++;
    p++;
cond:
    if (i < 0x27b) goto body;
    return 0;
}
