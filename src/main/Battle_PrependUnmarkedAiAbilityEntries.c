#include "battle_action.h"

extern void *List_Prepend(void *, void *);
extern u16 List_Count(void *);

#pragma opt_strength_reduction off
void Battle_PrependUnmarkedAiAbilityEntries(UnitAiAbilityList *abilityList)
{
    s32 i = 0;
    goto cond;
body:
    if (abilityList->records[i].listExclusionMark == 0) {
        abilityList->head = List_Prepend(abilityList->head, &abilityList->records[i]);
    }
    i++;
cond:
    if (i < ((volatile UnitAiAbilityList *)abilityList)->abilityRecordCount) goto body;
    abilityList->linkedAbilityCount = List_Count(abilityList->head);
}
#pragma opt_strength_reduction reset
