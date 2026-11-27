#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *SystemData_GetIndexedTwoBitRecord(s32 idx)
{
    u8 *t = SystemData_GetTable(20);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 179) {
        idx = 179;
    }
    return t + (idx) * 20;
}
