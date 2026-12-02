#pragma opt_lifetimes off
#pragma opt_propagation off
#include "ability_data.h"
#pragma opt_loop_invariants off
#include "battle_action.h"
extern UnitAiAbilityList *Battle_GetCurrentAiAbilityList(UnitAiRuntime *aiContext);
extern void List_RemoveAllAndUpdateHead(UnitAiAbilityList *listHeadRef);
extern void Battle_PrependMatchingLoadoutAiAbilityEntries(u32 unit, UnitAiAbilityList *abilityList, u32 resourceBudget);
extern void Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(UnitAiAbilityList *abilityList);
extern void Battle_PrependUnmarkedAiAbilityEntries(UnitAiAbilityList *abilityList);
extern void List_RemoveAndUpdateHead(UnitAiAbilityList *listHeadRef, UnitAiAbilityRecord *nodeToRemove);
extern s32 Ability_PassesRestrictedAiAbilityFilter(u32 abilityId);
extern s32 Ability_IsKindTen(u32 abilityId);
extern s16 List_Count(UnitAiAbilityRecord *listHead);
s32 Battle_BuildFilteredAiAbilityList(UnitAiRuntime *aiContext, u32 filterOptions)
{
    u32 filterFlags;
    u32 filterMode;
    UnitAiAbilityList *abilityList;
    UnitAiAbilityRecord *abilityNode;
    UnitAiAbilityRecord *nextAbilityNode;
    filterFlags = filterOptions & ~0xff;
    filterMode = filterOptions & 0xff;
    abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    List_RemoveAllAndUpdateHead(abilityList);
    if (filterFlags & 0x100) {
        Battle_PrependMatchingLoadoutAiAbilityEntries(aiContext->actingUnit, abilityList, aiContext->abilityCostBudget);
    } else if (filterFlags & 0x400) {
        Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(abilityList);
    } else {
        Battle_PrependUnmarkedAiAbilityEntries(abilityList);
    }
    abilityNode = abilityList->head;
    goto cond;
body:
    nextAbilityNode = abilityNode->next;
    if (aiContext->scriptFlags & 0x10) {
        if (Ability_PassesRestrictedAiAbilityFilter(abilityNode->abilityId) == 0) {
            List_RemoveAndUpdateHead(abilityList, abilityNode);
            goto next;
        }
    }
    if ((filterFlags & 0x200) == 0) {
        if (Ability_IsKindTen(abilityNode->abilityId) != 0) {
            List_RemoveAndUpdateHead(abilityList, abilityNode);
            goto next;
        }
    } else {
        if (Ability_IsKindTen(abilityNode->abilityId) == 0) {
            List_RemoveAndUpdateHead(abilityList, abilityNode);
            goto next;
        }
    }
    switch (filterMode) {
    case 1:
        if (AbilityData_GetRecord(abilityNode->abilityId)->flags.bits.unk_24 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 2:
        if (abilityNode->abilityId != 0x31f) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 3:
        if (AbilityData_GetRecord(abilityNode->abilityId)->flags.bits.unk_25 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 4:
        if (AbilityData_GetRecord(abilityNode->abilityId)->flags.bits.unk_26 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 5:
        {
            AbilityDataRecord *abilityRecord = AbilityData_GetRecord(abilityNode->abilityId);
            if (abilityRecord->flags.bits.unk_26 == 0 && abilityRecord->flags.bits.unk_25 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
        }
        break;
    }
next:
    abilityNode = nextAbilityNode;
cond:
    if (abilityNode != 0) goto body;
    abilityList->linkedAbilityCount = List_Count(abilityList->head);
    return abilityList->linkedAbilityCount;
}
