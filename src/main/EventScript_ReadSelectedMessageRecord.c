#include "save_data.h"

extern s32 EventScript_GetMessageData(void);
extern u32 EventScript_GetSecondaryResourceSection(void);
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern void EventMessage_ReadRecord(s32, u32, u32, u32);

void EventScript_ReadSelectedMessageRecord(u32 messageRecord)
{
    s32 messageData = EventScript_GetMessageData();
    u32 secondaryResourceSection = EventScript_GetSecondaryResourceSection();
    SaveSceneLoadParameters *sceneLoadParameters = SaveData_GetSceneLoadParameters();
    if (messageData == -1) return;
    EventMessage_ReadRecord(messageData, secondaryResourceSection, sceneLoadParameters->selectedMessageRecordIndex, messageRecord);
}
