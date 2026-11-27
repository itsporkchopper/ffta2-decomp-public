#include "types.h"
extern u16 *AbilityGroup_GetData(void *a);
extern u16 *AbilityEntry_GetData(s32 i);
s32 AbilityGroup_FindEntryIndex(void *abilityGroupId, u32 abilityId) {
    u16 *groupBounds;
    s32 i;
    if (abilityGroupId == 0) return -1;
    if (abilityId == 0) return -1;
    groupBounds = AbilityGroup_GetData(abilityGroupId);
    i = groupBounds[0];
    goto cond;
body:
    {
        u32 entryAbilityId = *AbilityEntry_GetData(i);
        if (entryAbilityId == abilityId) return i;
    }
    i++;
cond:
    if (i <= groupBounds[1]) goto body;
    return -2;
}
