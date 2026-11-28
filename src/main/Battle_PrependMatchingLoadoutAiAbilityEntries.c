#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#include "types.h"

typedef struct { u8 p0[0x10]; u16 abilityId; u8 p1[7]; u8 listExclusionMark; u8 p2[2]; } LoadoutMatchingAiAbilityRecordView;
typedef struct { void *head; u16 linkedAbilityCount; s16 abilityRecordCount; LoadoutMatchingAiAbilityRecordView abilityRecords[1]; } LoadoutMatchingAiAbilityListPrefixView;
extern s32 Unit_BuildUsableFilteredLoadoutAbilityRows(s32, void *, void *, s32);
extern void *List_Prepend(void *, void *);
extern u16 List_Count(void *);

void Battle_PrependMatchingLoadoutAiAbilityEntries(void *unit, LoadoutMatchingAiAbilityListPrefixView *abilityList, s32 resourceBudget)
{
    LoadoutMatchingAiAbilityRecordView *abilityRecordsBase;
    u8 loadoutRowWorkspace[0x400];
    s32 usableLoadoutRowCount;
    s32 loadoutRowIndex;
    LoadoutMatchingAiAbilityListPrefixView *loadoutIndexedListView;
    u32 loadoutAbilityId;
    LoadoutMatchingAiAbilityRecordView *scannedAbilityRecord;
    s32 abilityRecordIndex;
    usableLoadoutRowCount = Unit_BuildUsableFilteredLoadoutAbilityRows(0x80, loadoutRowWorkspace, unit, resourceBudget);
    abilityRecordsBase = abilityList->abilityRecords;
    loadoutRowIndex = 0;
    goto ocond;
obody:
    abilityRecordIndex = 0;
    goto icond;
ibody:
    loadoutAbilityId = *(u16 *)(loadoutRowWorkspace + loadoutRowIndex * 8);
    loadoutIndexedListView = (LoadoutMatchingAiAbilityListPrefixView *)((u8 *)abilityList + loadoutRowIndex * sizeof(LoadoutMatchingAiAbilityRecordView));
    scannedAbilityRecord = &abilityRecordsBase[abilityRecordIndex];
    if (scannedAbilityRecord->abilityId == loadoutAbilityId && loadoutIndexedListView->abilityRecords[0].listExclusionMark == 0) {
        abilityList->head = List_Prepend(abilityList->head, scannedAbilityRecord);
        goto next;
    }
    abilityRecordIndex++;
icond:
    if (abilityRecordIndex < ((volatile LoadoutMatchingAiAbilityListPrefixView *)abilityList)->abilityRecordCount) goto ibody;
next:
    loadoutRowIndex++;
ocond:
    if (loadoutRowIndex < usableLoadoutRowCount) goto obody;
    abilityList->linkedAbilityCount = List_Count(abilityList->head);
}
