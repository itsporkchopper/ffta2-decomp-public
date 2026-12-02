#include "event_script_context.h"
#include "save_data.h"
extern s32 EventAudio_GetPlayer(u32);
extern SaveSceneLoadParameters *SaveData_GetSceneLoadParameters(void);
extern void Sound_UnloadCommonBanks(u32);
extern s32 EventAudio_LoadMidi(u32);
extern void EventAudio_SetPlayer(u32, s32);
extern void EventAudio_SetCurrentMidiId(u32);
s32 EventScript_OpLoadMidi(EventScriptContext *opcodeContext, u8 *opcodeCommand)
{
    u32 commandView = (u32)opcodeCommand;
    s32 player;
    SaveSceneLoadParameters *sceneLoadParameters;
    s32 loadedPlayer;
    player = EventAudio_GetPlayer(0);
    commandView = ((u8 *)commandView)[2];
    sceneLoadParameters = SaveData_GetSceneLoadParameters();
    if (player != 0) return 0x10;
    if (commandView == 0xff) commandView = sceneLoadParameters->midiId;
    if (commandView == 0x11) Sound_UnloadCommonBanks(7);
    loadedPlayer = EventAudio_LoadMidi(commandView);
    if (loadedPlayer == 0) return 0x10;
    opcodeContext->waitValue = 0;
    EventAudio_SetPlayer(0, loadedPlayer);
    EventAudio_SetCurrentMidiId(commandView);
    return 0x25;
}
