#include "battle_action.h"

/* each read adds list + offset + field; records[i].field computes the record address once (no match) */
#define ABILITY_LIST_FIELD_OFFSET(field) ((u32)&((UnitAiAbilityList *)0)->field)

extern s32 Ability_AllowsAiReferenceAbilityComparison(s32);
extern void *List_Prepend(void *, void *);
extern u16 List_Count(void *);

#pragma opt_strength_reduction off
void Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(UnitAiAbilityList *abilityList)
{
    s32 abilityRecordIndex = 0;
    s32 abilityRecordByteOffset;
    goto cond;
body:
    abilityRecordByteOffset = abilityRecordIndex * sizeof(UnitAiAbilityRecord);
    if (Ability_AllowsAiReferenceAbilityComparison(*(u16 *)((u8 *)abilityList + abilityRecordByteOffset + ABILITY_LIST_FIELD_OFFSET(records[0].abilityId))) != 0
        && *((u8 *)abilityList + abilityRecordByteOffset + ABILITY_LIST_FIELD_OFFSET(records[0].listExclusionMark)) == 0) {
        abilityList->head = List_Prepend(abilityList->head, (u8 *)abilityList->records + abilityRecordByteOffset);
    }
    abilityRecordIndex++;
cond:
    if (abilityRecordIndex < ((volatile UnitAiAbilityList *)abilityList)->abilityRecordCount) goto body;
    abilityList->linkedAbilityCount = List_Count(abilityList->head);
}
#pragma opt_strength_reduction reset
