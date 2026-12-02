#include "entry_data.h"
#include "entry_state.h"
extern struct { s8 b0; u8 pad; s16 typeOneAndTwoStateFilteredEntryCount; u16 h4; } gMenuWidgetEntryResultCountersAndLastEntryId;
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32);
extern s32 MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(MenuWidgetSavedEntryRecord *);
#pragma opt_common_subs off
void MenuWidget_RecountTypeOneAndTwoStateFilteredEntries(void)
{
    u32 i;
    u16 filteredEntryCount = 0;
    MenuEntryDefinition *entryDefinition;
    MenuWidgetSavedEntryRecord *savedEntryRecord;
    if (SystemData_GetTable(SYSTEM_DATA_MENU_ENTRY) == 0) return;
    i = 0;
    goto cond;
body:
    {
        entryDefinition = SystemData_GetMenuEntryDefinition((u16)i);
        savedEntryRecord = MenuWidget_GetSavedEntryRecord((u16)i);
        if (entryDefinition != 0 && savedEntryRecord != 0) {
            if (entryDefinition->entryKind != 1) { if (entryDefinition->entryKind != 2) goto skip; }
            if (MenuWidget_IsEntryRecordInStatesThreeToEightOrTenToTwelve(savedEntryRecord) != 0) filteredEntryCount = filteredEntryCount + 1;
skip:;
        }
    }
    i++;
cond:
    if ((s32)i < 0x200) goto body;
    gMenuWidgetEntryResultCountersAndLastEntryId.typeOneAndTwoStateFilteredEntryCount = filteredEntryCount;
}
