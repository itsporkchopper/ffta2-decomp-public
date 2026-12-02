#include "ability_data.h"

s32 AbilityGroup_FindEntryIndex(s32 abilityGroupId, u32 abilityId) {
    AbilityGroupData *groupBounds;
    s32 i;
    if (abilityGroupId == 0) return -1;
    if (abilityId == 0) return -1;
    groupBounds = AbilityGroup_GetData(abilityGroupId);
    i = groupBounds->firstEntryIndex;
    goto cond;
body:
    {
        u32 entryAbilityId = AbilityEntry_GetData(i)->abilityId;
        if (entryAbilityId == abilityId) return i;
    }
    i++;
cond:
    if (i <= groupBounds->lastEntryIndex) goto body;
    return -2;
}
