#include "ability_data.h"

AbilityEntryData *AbilityEntry_GetData(s32 idx)
{
    AbilityEntryData *t = SystemData_GetTable(SYSTEM_DATA_ABILITY_ENTRY);
    if (t == 0) {
        return 0;
    }
    if (idx < 0) {
        idx = 0;
    } else if (idx > 721) {
        idx = 721;
    }
    return &t[idx];
}
