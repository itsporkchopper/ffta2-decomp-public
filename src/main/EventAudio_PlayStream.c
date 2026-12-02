#include "types.h"

extern const char gBgmStreamPathFmt[];
extern void OS_SPrintf(char *, const char *, s32);
extern void AudioStream_PlayFile(char *);
extern void AudioStream_SetVolumePercent(s32);

void EventAudio_PlayStream(s32 a, s32 targetPercent)
{
    char buf[0x40];
    if (a == 0) a = 0x19;
    OS_SPrintf(buf, gBgmStreamPathFmt, a);
    AudioStream_PlayFile(buf);
    AudioStream_SetVolumePercent(targetPercent);
}
