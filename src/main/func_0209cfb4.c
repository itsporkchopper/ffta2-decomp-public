#include "types.h"
extern s32 EventAudio_IsStreamActive(void);
extern void AudioStream_RequestDrain(void);
s32 func_0209cfb4(void *o, void *p)
{
    if (EventAudio_IsStreamActive() == 0) return 0x10;
    AudioStream_RequestDrain();
    return 0x26;
}
