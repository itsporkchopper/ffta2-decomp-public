#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *SystemData_GetShopItemEntry(s32 idx)
{
    u8 *t = SystemData_GetTable(17);
    if (t == 0) {
        return 0;
    }
    if (idx < 412) {
        idx = 412;
    } else if (idx > 430) {
        idx = 430;
    }
    return t + (idx - 412) * 8;
}
