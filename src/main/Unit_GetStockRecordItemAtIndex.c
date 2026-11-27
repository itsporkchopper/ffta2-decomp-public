#include "types.h"
extern u16 *SystemData_GetUnitStockItemRecord();
u32 Unit_GetStockRecordItemAtIndex(u32 a, u32 b)
{
    u16 *p = SystemData_GetUnitStockItemRecord();
    if (p == 0) return 0;
    switch (b) {
    case 0: return p[0];
    case 1: return p[1];
    case 2: return p[2];
    case 3: return p[3];
    }
    return 0;
}
