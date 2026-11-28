#include "event_script_opcode.h"
extern s32 EventAudio_GetPlayer(u8 a);
extern void SndPlayer_FadeVolume(s32 a, s32 b, s32 c);
s32 EventScript_OpFadeSelectedSoundEffectVolume(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    s32 r = EventAudio_GetPlayer(cmd[5] != 0 ? 2 : 1);
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = cmd[2] | (cmd[3] << 8);
    SndPlayer_FadeVolume(r, *(s32 *)(self + 8), cmd[4]);
    return 0x12;
}
