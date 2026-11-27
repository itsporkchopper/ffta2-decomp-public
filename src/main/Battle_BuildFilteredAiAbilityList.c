#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"
#pragma opt_loop_invariants off
typedef struct FilteredAiAbilityNodePrefixView { struct FilteredAiAbilityNodePrefixView *next; u8 p[0xc]; u16 abilityId; } FilteredAiAbilityNodePrefixView;
typedef struct { FilteredAiAbilityNodePrefixView *head; s16 linkedAbilityCount; } FilteredAiAbilityListPrefixView;
typedef struct { u32 pad : 24; u32 b24 : 1; u32 b25 : 1; u32 b26 : 1; } R;
typedef struct { u8 p[0x20]; R r; } FilteredAiAbilityRecordPrefixView;
typedef struct { u32 actingUnit; u8 p[6]; u16 ha; u8 pc[0x70]; u16 abilityResourceBudget; } FilteredAiAbilityContextPrefixView;
extern FilteredAiAbilityListPrefixView *Battle_GetCurrentAiAbilityList(FilteredAiAbilityContextPrefixView *aiContext);
extern void List_RemoveAllAndUpdateHead(FilteredAiAbilityListPrefixView *listHeadRef);
extern void Battle_PrependMatchingLoadoutAiAbilityEntries(u32 unit, FilteredAiAbilityListPrefixView *abilityList, u32 resourceBudget);
extern void Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(FilteredAiAbilityListPrefixView *abilityList);
extern void Battle_PrependUnmarkedAiAbilityEntries(FilteredAiAbilityListPrefixView *abilityList);
extern void List_RemoveAndUpdateHead(FilteredAiAbilityListPrefixView *listHeadRef, FilteredAiAbilityNodePrefixView *nodeToRemove);
extern s32 Ability_PassesRestrictedAiAbilityFilter(u32 abilityId);
extern s32 Ability_IsKindTen(u32 abilityId);
extern FilteredAiAbilityRecordPrefixView *AbilityData_GetRecord(u32 abilityId);
extern s16 List_Count(FilteredAiAbilityNodePrefixView *listHead);
s32 Battle_BuildFilteredAiAbilityList(FilteredAiAbilityContextPrefixView *aiContext, u32 filterOptions)
{
    u32 filterFlags;
    u32 filterMode;
    FilteredAiAbilityListPrefixView *abilityList;
    FilteredAiAbilityNodePrefixView *abilityNode;
    FilteredAiAbilityNodePrefixView *nextAbilityNode;
    filterFlags = filterOptions & ~0xff;
    filterMode = filterOptions & 0xff;
    abilityList = Battle_GetCurrentAiAbilityList(aiContext);
    List_RemoveAllAndUpdateHead(abilityList);
    if (filterFlags & 0x100) {
        Battle_PrependMatchingLoadoutAiAbilityEntries(aiContext->actingUnit, abilityList, aiContext->abilityResourceBudget);
    } else if (filterFlags & 0x400) {
        Battle_PrependUnmarkedReferenceComparableAiAbilityEntries(abilityList);
    } else {
        Battle_PrependUnmarkedAiAbilityEntries(abilityList);
    }
    abilityNode = abilityList->head;
    goto cond;
body:
    nextAbilityNode = abilityNode->next;
    if (aiContext->ha & 0x10) {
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
        if (AbilityData_GetRecord(abilityNode->abilityId)->r.b24 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 2:
        if (abilityNode->abilityId != 0x31f) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 3:
        if (AbilityData_GetRecord(abilityNode->abilityId)->r.b25 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 4:
        if (AbilityData_GetRecord(abilityNode->abilityId)->r.b26 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
        break;
    case 5:
        {
            FilteredAiAbilityRecordPrefixView *abilityRecord = AbilityData_GetRecord(abilityNode->abilityId);
            if (abilityRecord->r.b26 == 0 && abilityRecord->r.b25 == 0) List_RemoveAndUpdateHead(abilityList, abilityNode);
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
