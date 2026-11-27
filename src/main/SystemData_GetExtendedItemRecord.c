#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *SystemData_GetExtendedItemRecord(s32 idx)
{
    u8 *t = SystemData_GetTable(18);
    if (t == 0) {
        return 0;
    }
    if (idx < 431) {
        idx = 431;
    } else if (idx > 634) {
        idx = 634;
    }
    return t + (idx - 431) * 8;
}
