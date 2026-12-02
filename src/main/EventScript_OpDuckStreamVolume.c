#include "event_script_context.h"
extern s32 EventAudio_IsStreamActive(void);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(s32 stepCount, s32 targetPercent);
s32 EventScript_OpDuckStreamVolume(EventScriptContext *opcodeContext, u8 *cmd) {
    s32 targetPercent;
    if (EventAudio_IsStreamActive() == 0) return 0x10;
    targetPercent = cmd[2] != 0 ? 0x32 : 0x64;
    if (targetPercent == AudioStream_GetVolumePercent()) return 0x10;
    AudioStream_FadeVolumePercent(0x3c, targetPercent);
    if (targetPercent == 0x32) {
        opcodeContext->waitValue = 0x1e;
        return 0x12;
    }
    return 0x10;
}
