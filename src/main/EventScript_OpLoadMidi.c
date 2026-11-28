#include "event_script_opcode.h"
extern s32 EventAudio_GetPlayer(u32);
extern u8 *SaveData_GetSceneLoadParameters(void);
extern void Sound_UnloadCommonBanks(u32);
extern s32 EventAudio_LoadMidi(u32);
extern void EventAudio_SetPlayer(u32, s32);
extern void EventAudio_SetCurrentMidiId(u32);
s32 EventScript_OpLoadMidi(EventScriptContext *opcodeContext, u8 *opcodeCommand)
{
    u32 *scriptView = (u32 *)opcodeContext;
    u32 commandView = (u32)opcodeCommand;
    s32 r4;
    u8 *g;
    s32 t;
    r4 = EventAudio_GetPlayer(0);
    commandView = ((u8 *)commandView)[2];
    g = SaveData_GetSceneLoadParameters();
    if (r4 != 0) return 0x10;
    if (commandView == 0xff) commandView = g[0xe];
    if (commandView == 0x11) Sound_UnloadCommonBanks(7);
    t = EventAudio_LoadMidi(commandView);
    if (t == 0) return 0x10;
    scriptView[2] = 0;
    EventAudio_SetPlayer(0, t);
    EventAudio_SetCurrentMidiId(commandView);
    return 0x25;
}
