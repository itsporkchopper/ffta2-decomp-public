#include "event_script_opcode.h"
extern s32 EventAudio_GetPlayer(u32);
extern void Sound_UnloadCommonBanks(u32);
extern u32 EventAudio_GetSoundEffectArchiveIndex(void);
extern s32 SndPlayer_LoadPackedArchive(u32, const char *, u32, u32);
extern const char gEventSePakPath[];
extern void EventAudio_SetPlayer(u32, s32);
s32 EventScript_OpLoadSoundEffects(EventScriptContext *opcodeContext, u8 *opcodeCommand)
{
    u32 *scriptView = (u32 *)opcodeContext;
    u32 commandView = (u32)opcodeCommand;
    s32 r;
    r = EventAudio_GetPlayer(1);
    commandView = ((u8 *)commandView)[2];
    if (r != 0) return 0x10;
    Sound_UnloadCommonBanks(0xe);
    r = SndPlayer_LoadPackedArchive(EventAudio_GetSoundEffectArchiveIndex(), gEventSePakPath, commandView, 1);
    scriptView[2] = 1;
    EventAudio_SetPlayer(1, r);
    return 0x25;
}
