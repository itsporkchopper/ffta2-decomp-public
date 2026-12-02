#include "types.h"
extern u32 MenuWidget_GetSavedEntryState(u32 entryId);
s32 EventScript_QuerySavedEntryState(u32 entryId)
{
    return MenuWidget_GetSavedEntryState(entryId);
}
