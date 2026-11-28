#include "event_script_opcode.h"
typedef struct { u8 pad[8]; u32 f8; u8 fc; } O;
extern s32 EventAudio_IsStreamActive(void);
extern u32 AudioStream_GetVolumePercent(void);
extern void AudioStream_FadeVolumePercent(u32, u32);
s32 EventScript_OpFadeStreamVolume(EventScriptContext *opcodeContext, u8 *p)
{
    O *o = (O *)opcodeContext;
    u32 v;
    if (EventAudio_IsStreamActive() == 0) return 0x10;
    if (p[4] == AudioStream_GetVolumePercent()) return 0x10;
    o->f8 = p[2] | (p[3] << 8);
    o->fc = v = p[4];
    AudioStream_FadeVolumePercent(o->f8, v);
    return 0x27;
}
