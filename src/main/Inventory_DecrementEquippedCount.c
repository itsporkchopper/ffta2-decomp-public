#include "types.h"
typedef struct { u16 id; s8 b2; s8 b3; } E;
extern E *Inventory_FindEntry(u32);
u32 Inventory_DecrementEquippedCount(u32 a)
{
    E *p;
    if (a < 1 || a > 0x19b) return 0;
    p = Inventory_FindEntry(a);
    if (p != 0) {
        if (p->b2 > 0) p->b2 = p->b2 - 1;
    }
    return 1;
}
