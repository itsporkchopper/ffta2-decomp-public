#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *SystemData_GetUnitStockItemRecord(s32 idx)
{
    u8 *t = SystemData_GetTable(24);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 120) {
        idx = 120;
    }
    return t + (idx) * 8;
}
