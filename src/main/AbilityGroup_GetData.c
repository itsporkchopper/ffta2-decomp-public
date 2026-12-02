#include "ability_data.h"

AbilityGroupData *AbilityGroup_GetData(s32 idx)
{
    AbilityGroupData *t = SystemData_GetTable(SYSTEM_DATA_ABILITY_GROUP);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 95) {
        idx = 95;
    }
    return &t[idx];
}
