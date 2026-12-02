#include "battle_action.h"

extern s32 Rand_NextU16(void);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, void *);
extern s32 Battle_CompareAiAbilityLimitPriority();

#pragma opt_strength_reduction off
s32 Battle_RandomizeAndSortAiAbilityRecordsForLimit(UnitAiAbilityRecord *abilityRecords, s32 abilityCount, s32 candidateLimit)
{
    u8 sortWorkspace[0x7c];
    s32 i;
    if (abilityCount <= candidateLimit) return abilityCount;
    i = 0;
    goto cond;
body:
    abilityRecords[i].shuffleKey = Rand_NextU16();
    i++;
cond:
    if (i < abilityCount) goto body;
    Array_SortRecordsWithWorkspace(sortWorkspace, abilityRecords, 0x1c, abilityCount, Battle_CompareAiAbilityLimitPriority);
    return candidateLimit;
}
