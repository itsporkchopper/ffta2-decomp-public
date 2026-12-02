#include "ability_data.h"

SPAbilityEntry *SystemData_GetRAbilityEntry(s32 idx)
{
    SPAbilityEntry *t = SystemData_GetTable(SYSTEM_DATA_R_ABILITY);
    if (t == 0) {
        return 0;
    }
    if (idx < 822) {
        idx = 822;
    } else if (idx > 850) {
        idx = 850;
    }
    return &t[idx - 822];
}
