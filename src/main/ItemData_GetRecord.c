#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *ItemData_GetRecord(s32 idx)
{
    u8 *t = SystemData_GetTable(16);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 411) {
        idx = 411;
    }
    return t + (idx) * 40;
}
