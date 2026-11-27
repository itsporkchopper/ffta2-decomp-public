#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *MenuWidget_GetItemRewardSelectionRecord(s32 idx)
{
    u8 *t = SystemData_GetTable(45);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 49) {
        idx = 49;
    }
    return t + (idx) * 8;
}
