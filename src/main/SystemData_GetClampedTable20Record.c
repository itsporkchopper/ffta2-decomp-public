#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *SystemData_GetClampedTable20Record(s32 idx)
{
    u8 *t = SystemData_GetTable(20);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 208) {
        idx = 208;
    }
    return t + (idx) * 20;
}
