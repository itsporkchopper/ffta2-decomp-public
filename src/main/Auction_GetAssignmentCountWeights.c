#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *Auction_GetAssignmentCountWeights(s32 idx)
{
    u8 *t = SystemData_GetTable(30);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 31) {
        idx = 31;
    }
    return t + (idx) * 4;
}
