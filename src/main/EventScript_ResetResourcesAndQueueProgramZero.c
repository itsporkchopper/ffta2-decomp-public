#include "types.h"

extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void func_02093e18(void);
extern void EventScript_SetSavedEventFileIndexThunk(void);
extern void EventScript_Enqueue(s32);

void EventScript_ResetResourcesAndQueueProgramZero(void)
{
    EventScript_ReleaseResourcesAndResetSelection(0);
    func_02093e18();
    EventScript_SetSavedEventFileIndexThunk();
    EventScript_Enqueue(0);
}
