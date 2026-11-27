#include "types.h"

extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void EventScript_GetSavedEventFileIndexThunk(void);
extern void EventScript_SetSavedEventFileIndexThunk(void);
extern void EventScript_Enqueue(s32);

void EventScript_ResetResourcesAndQueueProgramZero(void)
{
    EventScript_ReleaseResourcesAndResetSelection(0);
    EventScript_GetSavedEventFileIndexThunk();
    EventScript_SetSavedEventFileIndexThunk();
    EventScript_Enqueue(0);
}
