#include "entry_data.h"
#include "entry_state.h"
#include "menu_widget_kinds.h"
#pragma opt_strength_reduction off
typedef struct { u8 assignedUnitCount : 3; u8 m : 2; u8 r : 3; } MenuWidgetEntryEvaluationSummary;
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern u32 MenuWidget_GetEntryInitialDayCountdown(u32 entryId);
extern s32 MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, MenuWidgetEntryGroupSummary *summaryOut);
extern s32 MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern void MenuWidget_InitializeEntryMemberEvaluationCountdown(u32 entryId, u32 dayCountdown);
extern void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void);
extern void MenuWidget_RecountStateFilteredAssignedUnits(void);
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern u32 UnitList_CollectUnits(u32 mode, u32 selectionArgument, u32 *out, u32 max);
extern void MenuWidget_StoreEntryEvaluationSummary(u32 entryId, MenuWidgetEntryEvaluationSummary *source, u32 resultCode);
void MenuWidget_InitializeEntryGroupCountdown(u32 entryId, s32 storeEvaluationSummary)
{
    MenuWidgetEntryGroupSummary groupSummary;
    u32 assignedUnits[6];
    MenuWidgetEntryEvaluationSummary evaluationSummary;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    MenuEntryDefinition *entryDefinition;
    u8 dayCountdown;
    u16 *memberEntryIds;
    s32 entryCount, k;
    savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    switch (savedEntryRecord->state) {
    case 1: case 2: case 3: case 10: case 11:
        break;
    case 0: case 4: case 5: case 6: case 7: case 8: case 9:
    default:
        return;
    }
    if (entryDefinition->entryKind == 5) return;
    dayCountdown = MenuWidget_GetEntryInitialDayCountdown(entryId);
    entryCount = MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, &groupSummary);
    k = 0;
    memberEntryIds = groupSummary.entryIds;
    goto c0;
b0:
    {
        MenuWidgetSavedEntryRecord *memberRecord = MenuWidget_GetSavedEntryRecord(memberEntryIds[k]);
        if (MenuWidget_IsEntryRecordInStatesFiveSixEightTenToTwelveOrFourteen(memberRecord) != 0) {
            memberRecord->countdown = dayCountdown;
        } else {
            MenuWidget_InitializeEntryMemberEvaluationCountdown(memberEntryIds[k], dayCountdown);
        }
    }
    k++;
c0:
    if (k < entryCount) goto b0;
    MenuWidget_RecountTypeOneAndTwoStateFilteredEntries();
    MenuWidget_RecountStateFilteredAssignedUnits();
    if (storeEvaluationSummary == 0) return;
    MI_CpuFill8(&evaluationSummary, 0, 1);
    evaluationSummary.assignedUnitCount = UnitList_CollectUnits(1, entryId, assignedUnits, 6);
    evaluationSummary.m = 1;
    MenuWidget_StoreEntryEvaluationSummary(entryId, &evaluationSummary, 0);
}
