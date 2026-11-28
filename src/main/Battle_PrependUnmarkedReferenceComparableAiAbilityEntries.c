#include "types.h"

typedef struct { void *head; u16 linkedAbilityCount; s16 abilityRecordCount; } ReferenceComparableAiAbilityListHeaderView;

extern s32 Ability_AllowsAiReferenceAbilityComparison(s32);
extern void *List_Prepend(void *, void *);
extern u16 List_Count(void *);

#pragma opt_strength_reduction off
void Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(ReferenceComparableAiAbilityListHeaderView *abilityList)
{
    s32 abilityRecordIndex = 0;
    s32 abilityRecordByteOffset;
    goto cond;
body:
    abilityRecordByteOffset = abilityRecordIndex * 0x1c;
    if (Ability_AllowsAiReferenceAbilityComparison(*(u16 *)((u8 *)abilityList + abilityRecordByteOffset + 0x18)) != 0 && *((u8 *)abilityList + abilityRecordByteOffset + 0x21) == 0) {
        abilityList->head = List_Prepend(abilityList->head, (u8 *)abilityList + 8 + abilityRecordByteOffset);
    }
    abilityRecordIndex++;
cond:
    if (abilityRecordIndex < ((volatile ReferenceComparableAiAbilityListHeaderView *)abilityList)->abilityRecordCount) goto body;
    abilityList->linkedAbilityCount = List_Count(abilityList->head);
}
#pragma opt_strength_reduction reset
