#include "event_script_context.h"
extern s32 EventAudio_IsStreamActive(void);
extern u32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(u32, u32);
s32 EventScript_OpFadeStreamVolume(EventScriptContext *opcodeContext, u8 *command)
{
    u32 targetPercent;
    if (EventAudio_IsStreamActive() == 0) return 0x10;
    if (command[4] == AudioStream_GetVolumePercent()) return 0x10;
    opcodeContext->waitValue = command[2] | (command[3] << 8);
    opcodeContext->waitByte = targetPercent = command[4];
    AudioStream_FadeVolumePercent(opcodeContext->waitValue, targetPercent);
    return 0x27;
}
