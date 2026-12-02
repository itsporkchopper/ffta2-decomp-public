#include "event_script_context.h"
extern u32 EventAudio_GetPlayer(u32);
extern void SndPlayer_FadeVolume(u32, u32, u32);
s32 EventScript_OpFadeSoundEffectVolume(EventScriptContext *opcodeContext, u8 *command)
{
    u32 player = EventAudio_GetPlayer(1);
    if (player == 0) return 0x10;
    opcodeContext->waitValue = command[2] | (command[3] << 8);
    SndPlayer_FadeVolume(player, opcodeContext->waitValue, command[4]);
    return 0x12;
}
