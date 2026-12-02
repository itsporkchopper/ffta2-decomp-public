#include "battle_action.h"
#include "battle_ai_random_comparator.h"
extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext);
extern void List_RemoveAndUpdateHead(UnitAiAbilityList *h, UnitAiAbilityRecord *node);
extern void Array_SortRecordsWithWorkspace(void *workspace, void *base, s32 recordSize, s32 recordCount, u32 compare);
extern UnitAiAbilityRecord *List_Prepend(UnitAiAbilityRecord *head, UnitAiAbilityRecord *node);
void Battle_SortAiAbilityListByMode(UnitAiRuntime *aiContext, s32 sortMode)
{
    UnitAiAbilityRecord *abilityNodes[32];
    u8 sortWorkspace[0x64];
    UnitAiAbilityList *abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    s32 n = 0;
    u32 comparator;
    goto c1;
b1:
    abilityNodes[n] = abilityList->head;
    List_RemoveAndUpdateHead(abilityList, abilityList->head);
    n++;
c1:
    if (abilityList->head != 0) goto b1;
    comparator = (u32)gBattleAiRandomSortComparator[sortMode];
    Array_SortRecordsWithWorkspace(sortWorkspace, abilityNodes, 4, n, comparator);
    n--;
    goto c2;
b2:
    abilityList->head = List_Prepend(abilityList->head, abilityNodes[n]);
    n--;
c2:
    if (n >= 0) goto b2;
}
