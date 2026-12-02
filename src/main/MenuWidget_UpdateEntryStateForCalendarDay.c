#include "entry_data.h"
#include "entry_state.h"
typedef struct { u8 a[28]; } B;
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_HasNonzeroEntryRecordResultCode(MenuWidgetSavedEntryRecord *savedEntryRecord);
extern u32 SaveData_GetCalendarMonth(void);
extern u32 SaveData_GetCalendarDayOfMonth(void);
extern void MenuWidget_ApplyEntryDayCountdown(u32 entryId, u32 flag);
extern void MenuWidget_BuildEntryGroupSummaryFromRecords(u32 entryId, void *summaryOut);
extern void MenuWidget_ApplyEntryGroupStateFourTransition(u32 entryId);
extern void MenuWidget_ProcessExpiredEntryGroupCountdown(u32 entryId, u32 flag);
extern void MenuWidget_ApplyEntryStateOneTransition(u32 entryId);
void MenuWidget_UpdateEntryStateForCalendarDay(u32 entryId)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    MenuEntryDefinition *entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    u16 groupSummary[14];
    s32 calendarDateMismatch;
    u32 dayCountdownCode;
    if (savedEntryRecord->countdown != 0) savedEntryRecord->countdown = savedEntryRecord->countdown - 1;
    if (savedEntryRecord->countdown != 0) return;
    switch (savedEntryRecord->state) {
    case 1:
        calendarDateMismatch = 0;
        if (MenuWidget_HasNonzeroEntryRecordResultCode(savedEntryRecord) == 0) return;
        if (entryDefinition->month != 0) {
            if (entryDefinition->month != SaveData_GetCalendarMonth()) calendarDateMismatch = 1;
        }
        if (entryDefinition->day != 0) {
            if (entryDefinition->day != SaveData_GetCalendarDayOfMonth()) calendarDateMismatch = 1;
        }
        if (calendarDateMismatch == 0) return;
        dayCountdownCode = entryDefinition->unk_11;
        if (dayCountdownCode == 0xfd) dayCountdownCode = entryDefinition->unk_12;
        if (dayCountdownCode != 0xff) return;
        MenuWidget_ApplyEntryDayCountdown(entryId, 0);
        return;
    case 2:
        if (entryDefinition->countdownStart == 0) return;
        MenuWidget_ApplyEntryDayCountdown(entryId, 0);
        return;
    case 3:
        MenuWidget_BuildEntryGroupSummaryFromRecords(entryId, groupSummary);
        entryDefinition = SystemData_GetMenuEntryDefinition(groupSummary[1]);
        if (entryDefinition->durationDays == 0) return;
        MenuWidget_ApplyEntryGroupStateFourTransition(entryId);
        return;
    case 7:
        MenuWidget_ProcessExpiredEntryGroupCountdown(entryId, 0);
        return;
    case 9:
        MenuWidget_ApplyEntryStateOneTransition(entryId);
        break;
    default:
        break;
    }
}
