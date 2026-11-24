#include "types.h"

extern s8 gAudioStreamActive;
extern s32 SND_RecvCommandReply(s32);
extern void AudioStream_StopAndCloseFile(void);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);

void AudioStream_Stop(void)
{
    u32 s;
    s32 i;

    if (gAudioStreamActive == 0) {
        return;
    }
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    AudioStream_StopAndCloseFile();
    s = SND_GetCurrentCommandTag();
    SND_FlushCommand(2);
    SND_WaitForCommandProc(s);
    SND_FlushCommand(0);
}
