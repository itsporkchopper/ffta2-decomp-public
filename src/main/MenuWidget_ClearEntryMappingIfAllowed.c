#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *record);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
void MenuWidget_ClearEntryMappingIfAllowed(u32 entryId)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(savedEntryRecord) != 0) {
        return;
    }
    MenuWidget_UpdateEntryMappedFlagsAndBytes(entryId, savedEntryRecord->mappingSelector, 0);
}
