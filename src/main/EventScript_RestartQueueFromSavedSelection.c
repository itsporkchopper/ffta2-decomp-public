#include "types.h"

extern void PartyMenu_SetEntryMode(s32);
extern void EventScript_ClearQueue(void);
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern void EventScript_GetSavedEventFileIndexThunk(void);
extern void EventScript_SetResumeEventFileIndex(void);
extern void EventScript_SetSavedEventFileIndexThunk(s32);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
extern void EventScript_Enqueue(s32);
extern void EventScript_RequestQueueStart(void);
extern u32 *SaveData_GetSecondaryBlockThunk(void);

void EventScript_RestartQueueFromSavedSelection(void)
{
    u32 *p;
    PartyMenu_SetEntryMode(4);
    EventScript_ClearQueue();
    EventScript_ReleaseResourcesAndResetSelection(0);
    EventScript_GetSavedEventFileIndexThunk();
    EventScript_SetResumeEventFileIndex();
    EventScript_SetSavedEventFileIndexThunk(0x29);
    EventScript_LoadResourcesFromSavedSelection(0);
    EventScript_Enqueue(1);
    EventScript_RequestQueueStart();
    p = SaveData_GetSecondaryBlockThunk();
    *p |= 0x200;
}
