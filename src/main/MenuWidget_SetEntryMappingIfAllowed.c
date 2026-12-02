#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern s32 MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidgetSavedEntryRecord *record);
extern void MenuWidget_UpdateEntryMappedFlagsAndBytes(u32, u32, s32);
void MenuWidget_SetEntryMappingIfAllowed(u32 entryId, u32 mappingSelector)
{
    if (MenuWidget_IsEntryRecordInStatesSevenEightOrTwelve(MenuWidget_GetSavedEntryRecord(entryId)) != 0) {
        return;
    }
    MenuWidget_UpdateEntryMappedFlagsAndBytes(entryId, mappingSelector, 1);
}
