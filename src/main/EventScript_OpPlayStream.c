#include "event_script_opcode.h"
#include "save_data.h"
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern void EventAudio_PlayStream(u32, u32);
s32 EventScript_OpPlayStream(EventScriptContext *scriptContext, u8 *command)
{
    SaveSceneLoadParameters *sceneLoadParameters = SaveData_GetSceneLoadParameters();
    u32 streamId = command[2];
    u32 volumePercent = command[3];
    if (streamId == 0xff) streamId = sceneLoadParameters->streamId;
    EventAudio_PlayStream(streamId, volumePercent);
    return 0x10;
}
