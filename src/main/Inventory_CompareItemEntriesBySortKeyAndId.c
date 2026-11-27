#include "types.h"
typedef struct { u16 a; u16 b; } E;
extern E *ItemData_GetRecord(u32 id);
s32 Inventory_CompareItemEntriesBySortKeyAndId(u16 *x, u16 *y)
{
    u32 b;
    u32 a;
    s32 r;
    a = *x;
    b = *y;
    r = 0;
    if (a >= 1 && a <= 0x19b) {
        E *p = ItemData_GetRecord(a);
        E *q = ItemData_GetRecord(b);
        r = p->b - q->b;
    }
    if (r == 0) r = a - b;
    return r;
}
