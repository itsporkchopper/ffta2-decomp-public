#include "ability_data.h"

SPAbilityEntry *SystemData_GetPAbilityEntry(s32 idx)
{
    SPAbilityEntry *t = SystemData_GetTable(SYSTEM_DATA_P_ABILITY);
    if (t == 0) {
        return 0;
    }
    if (idx < 851) {
        idx = 851;
    } else if (idx > 890) {
        idx = 890;
    }
    return &t[idx - 851];
}
