#include "types.h"

extern u8 *SystemData_GetTable(u32 id);

u8 *SystemData_GetReactionAbilityFlagConstraints(s32 idx)
{
    u8 *t = SystemData_GetTable(20);
    if (t == 0) {
        return 0;
    }
    if (idx < 822) {
        idx = 822;
    } else if (idx > 850) {
        idx = 850;
    }
    return t + (idx - 642) * 20;
}
