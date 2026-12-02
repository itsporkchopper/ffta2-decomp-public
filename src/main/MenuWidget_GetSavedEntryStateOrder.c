#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
u32 MenuWidget_GetSavedEntryStateOrder(u32 entryId)
{
    return MenuWidget_GetSavedEntryRecord(entryId)->stateOrder;
}
