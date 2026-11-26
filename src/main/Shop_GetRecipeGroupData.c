#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *Shop_GetRecipeGroupData(s32 idx)
{
    u8 *t = SystemData_GetTable(25);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 105) {
        idx = 105;
    }
    return t + (idx) * 44;
}
