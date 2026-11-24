#include "types.h"
extern u16 *func_020cb02c(void *a);
extern u16 *func_020cb190(s32 i);
s32 AbilityGroup_FindEntryIndex(void *abilityGroupId, u32 abilityId) {
    u16 *groupBounds;
    s32 i;
    if (abilityGroupId == 0) return -1;
    if (abilityId == 0) return -1;
    groupBounds = func_020cb02c(abilityGroupId);
    i = groupBounds[0];
    goto cond;
body:
    {
        u32 entryAbilityId = *func_020cb190(i);
        if (entryAbilityId == abilityId) return i;
    }
    i++;
cond:
    if (i <= groupBounds[1]) goto body;
    return -2;
}
