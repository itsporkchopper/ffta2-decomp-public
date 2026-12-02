#include "ability_data.h"

SystemDataBitRecord *SystemData_GetReactionAbilityFlagConstraints(s32 idx)
{
    SystemDataBitRecord *t = SystemData_GetTable(SYSTEM_DATA_BIT_RECORD);
    if (t == 0) {
        return 0;
    }
    if (idx < 822) {
        idx = 822;
    } else if (idx > 850) {
        idx = 850;
    }
    return &t[idx - 642];
}
