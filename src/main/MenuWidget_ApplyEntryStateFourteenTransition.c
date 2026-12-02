#include "types.h"
extern void MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
void MenuWidget_ApplyEntryStateFourteenTransition(u32 entryId)
{
    MenuWidget_GetSavedEntryRecord(entryId);
    MenuWidget_TransitionEntryState(entryId, 0xe, 0);
}
