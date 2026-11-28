#include "event_script_opcode.h"
extern s32 EventAudio_IsStreamActive(void);
extern s32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(s32 a, s32 b);
s32 EventScript_OpDuckStreamVolume(EventScriptContext *opcodeContext, u8 *cmd) {
    u8 *self = (u8 *)opcodeContext;
    s32 v;
    if (EventAudio_IsStreamActive() == 0) return 0x10;
    v = cmd[2] != 0 ? 0x32 : 0x64;
    if (v == AudioStream_GetVolumePercent()) return 0x10;
    AudioStream_FadeVolumePercent(0x3c, v);
    if (v == 0x32) {
        *(s32 *)(self + 8) = 0x1e;
        return 0x12;
    }
    return 0x10;
}
