#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u32 *SystemData_GetEntryGridCellRecord(s32 idx)
{
    u8 *t = SystemData_GetTable(15);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 0x1ff) {
        idx = 0x1ff;
    }
    return (u32 *)t + idx;
}
