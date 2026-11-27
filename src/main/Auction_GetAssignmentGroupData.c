#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *Auction_GetAssignmentGroupData(s32 idx)
{
    u8 *t = SystemData_GetTable(32);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 7) {
        idx = 7;
    }
    return t + (idx) * 16;
}
