#include "event_script_opcode.h"
extern u32 EventAudio_GetPlayer(u32);
extern void SndPlayer_FadeVolume(u32, u32, u32);
s32 EventScript_OpFadeSoundEffectVolume(EventScriptContext *opcodeContext, u8 *command)
{
    u32 *scriptView = (u32 *)opcodeContext;
    u32 r = EventAudio_GetPlayer(1);
    if (r == 0) return 0x10;
    scriptView[2] = command[2] | (command[3] << 8);
    SndPlayer_FadeVolume(r, scriptView[2], command[4]);
    return 0x12;
}
