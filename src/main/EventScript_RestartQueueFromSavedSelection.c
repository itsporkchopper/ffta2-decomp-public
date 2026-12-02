#include "save_data.h"

extern void PartyMenu_SetEntryMode(s32);
extern void EventScript_ClearQueue(void);
extern void EventScript_ReleaseResourcesAndResetSelection(s32);
extern u16 EventScript_GetSavedEventFileIndexThunk(void);
extern void EventScript_SetResumeEventFileIndex(u16 resumeEventFileIndex);
extern void EventScript_SetSavedEventFileIndexThunk(u16 eventFileIndex);
extern void EventScript_LoadResourcesFromSavedSelection(s32);
extern void EventScript_Enqueue(s32);
extern void EventScript_RequestQueueStart(void);
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);

void EventScript_RestartQueueFromSavedSelection(void)
{
    SaveSecondaryBlock *secondarySaveBlock;
    PartyMenu_SetEntryMode(4);
    EventScript_ClearQueue();
    EventScript_ReleaseResourcesAndResetSelection(0);
    EventScript_SetResumeEventFileIndex(
        EventScript_GetSavedEventFileIndexThunk());
    EventScript_SetSavedEventFileIndexThunk(0x29);
    EventScript_LoadResourcesFromSavedSelection(0);
    EventScript_Enqueue(1);
    EventScript_RequestQueueStart();
    secondarySaveBlock = SaveData_GetSecondaryBlockThunk();
    secondarySaveBlock->controlFlags.preserveSavedState = 1;
}
