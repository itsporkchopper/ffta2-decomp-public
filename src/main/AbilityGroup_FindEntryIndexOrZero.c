#include "types.h"

extern s32 AbilityGroup_FindEntryIndex(s32 abilityGroupId, s32 abilityId);

s32 AbilityGroup_FindEntryIndexOrZero(s32 abilityId, s32 abilityGroupId)
{
    s32 entryIndex = AbilityGroup_FindEntryIndex(abilityGroupId, abilityId);
    if (entryIndex >= 0) {
        if (entryIndex != 0) {
            return entryIndex;
        }
    }
    return 0;
}
