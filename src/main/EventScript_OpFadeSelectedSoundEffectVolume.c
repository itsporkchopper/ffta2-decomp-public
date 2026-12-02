#include "event_script_context.h"
extern s32 EventAudio_GetPlayer(u8 playerIndex);
extern void SndPlayer_FadeVolume(s32 player, s32 fadeStepCount, s32 targetVolumePercent);
s32 EventScript_OpFadeSelectedSoundEffectVolume(EventScriptContext *opcodeContext, u8 *cmd) {
    s32 player = EventAudio_GetPlayer(cmd[5] != 0 ? 2 : 1);
    if (player == 0) return 0x10;
    opcodeContext->waitValue = cmd[2] | (cmd[3] << 8);
    SndPlayer_FadeVolume(player, opcodeContext->waitValue, cmd[4]);
    return 0x12;
}
