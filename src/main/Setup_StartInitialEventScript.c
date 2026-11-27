#include "types.h"

extern char abs_0000ffff[];
extern void EventScript_SetPendingSceneResourceEntryId(s32);
extern void EventScript_CreateQueueTask(s32);
extern void EventScript_QueueSceneEntry(s32);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
extern void EventScript_RequestQueueStart(void);

void Setup_StartInitialEventScript(void)
{
    EventScript_SetPendingSceneResourceEntryId((s32)abs_0000ffff);
    EventScript_CreateQueueTask(0x82);
    EventScript_QueueSceneEntry(1);
    EventScript_LoadResourcesFromSavedSelection(0);
    EventScript_RequestQueueStart();
}
