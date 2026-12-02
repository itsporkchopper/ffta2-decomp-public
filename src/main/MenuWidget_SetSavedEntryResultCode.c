#include "types.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
void MenuWidget_SetSavedEntryResultCode(u32 entryId, u8 resultCode)
{
    MenuWidgetSavedEntryRecord *savedEntryRecord = MenuWidget_GetSavedEntryRecord(entryId);
    if (savedEntryRecord->resultCode != resultCode) {
        savedEntryRecord->resultCode = resultCode;
    }
}
