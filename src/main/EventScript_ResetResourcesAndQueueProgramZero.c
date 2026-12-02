#include "types.h"

extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern u16 EventScript_GetSavedEventFileIndexThunk(void);
extern void EventScript_SetSavedEventFileIndexThunk(u16 eventFileIndex);
extern void EventScript_Enqueue(s32);

void EventScript_ResetResourcesAndQueueProgramZero(void)
{
    EventScript_ReleaseResourcesAndResetSelection(0);
    EventScript_SetSavedEventFileIndexThunk(EventScript_GetSavedEventFileIndexThunk());
    EventScript_Enqueue(0);
}
