#include "types.h"
#include "entry_state.h"
extern MenuWidgetSavedEntryRecord *MenuWidget_GetSavedEntryRecord(u32 entryId);
extern void MenuWidget_TransitionEntryState(u32, s32, s32);
void MenuWidget_AdvanceEntryResultPresentationState(u32 entryId)
{
    switch (MenuWidget_GetSavedEntryRecord(entryId)->state) {
    case 5:
        MenuWidget_TransitionEntryState(entryId, 6, 0);
        break;
    case 10:
        MenuWidget_TransitionEntryState(entryId, 11, 0);
        break;
    }
}
