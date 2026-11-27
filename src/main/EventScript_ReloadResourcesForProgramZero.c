#include "types.h"
extern void func_020977d0();
extern void EventScript_ClearQueue();
extern void EventScript_Enqueue(s32);
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void func_02093e0c(s32);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
void EventScript_ReloadResourcesForProgramZero(void)
{
    func_020977d0();
    EventScript_ClearQueue();
    EventScript_Enqueue(0);
    EventScript_ReleaseResourcesAndResetSelection(0);
    func_02093e0c(0x27);
    EventScript_LoadResourcesFromSavedSelection(0);
}
