#include "event_script_opcode.h"
extern u32 EventAudio_GetPlayer(u32);
extern void SndPlayer_FadeVolume(u32, u32, u32);
s32 EventScript_OpFadeSoundEffectVolume(EventScriptContext *opcodeContext, u8 *p)
{
    u32 *o = (u32 *)opcodeContext;
    u32 r = EventAudio_GetPlayer(1);
    if (r == 0) return 0x10;
    o[2] = p[2] | (p[3] << 8);
    SndPlayer_FadeVolume(r, o[2], p[4]);
    return 0x12;
}
