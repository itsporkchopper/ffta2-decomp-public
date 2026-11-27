#include "types.h"
typedef struct { u16 a; u16 b; } T;
extern T *ItemData_GetRecord(u32 id);
s32 ItemMenu_CompareItemsBySortKey(u16 *x, u16 *y)
{
    u32 a = *x;
    u32 b = *y;
    T *p = ItemData_GetRecord(a);
    T *q = ItemData_GetRecord(b);
    if (p == 0 || q == 0) {
        return a - b;
    }
    return p->b - q->b;
}
