#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
u32 MenuWidget_GetSavedEntryDisplayValue(u32 entryId)
{
    return MenuWidget_GetSavedEntryRecord(entryId)->countdown;
}
