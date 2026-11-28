#include "event_script_opcode.h"
typedef struct { u8 pad[8]; u32 f8; u8 fc; } O;
extern s32 EventAudio_IsStreamActive(void);
extern u32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(u32, u32);
s32 EventScript_OpFadeStreamVolume(EventScriptContext *opcodeContext, u8 *command)
{
    O *scriptView = (O *)opcodeContext;
    u32 v;
    if (EventAudio_IsStreamActive() == 0) return 0x10;
    if (command[4] == AudioStream_GetVolumePercent()) return 0x10;
    scriptView->f8 = command[2] | (command[3] << 8);
    scriptView->fc = v = command[4];
    AudioStream_FadeVolumePercent(scriptView->f8, v);
    return 0x27;
}
