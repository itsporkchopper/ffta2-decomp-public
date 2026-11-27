#include "types.h"
extern void EventScript_ResetSceneLocalVariablesAndFlags();
extern void EventScript_ClearQueue();
extern void EventScript_Enqueue(s32);
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void EventScript_SetSavedEventFileIndexThunk(s32);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
void EventScript_ReloadResourcesForProgramZero(void)
{
    EventScript_ResetSceneLocalVariablesAndFlags();
    EventScript_ClearQueue();
    EventScript_Enqueue(0);
    EventScript_ReleaseResourcesAndResetSelection(0);
    EventScript_SetSavedEventFileIndexThunk(0x27);
    EventScript_LoadResourcesFromSavedSelection(0);
}
