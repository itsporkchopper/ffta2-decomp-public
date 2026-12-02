#include "ability_data.h"

AbilityVisualEntry *SystemData_GetAbilityVisualEntry(s32 idx)
{
    AbilityVisualEntry *t = SystemData_GetTable(SYSTEM_DATA_ABILITY_VISUAL);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 821) {
        idx = 821;
    }
    return &t[idx];
}
