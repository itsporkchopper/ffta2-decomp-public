#include "types.h"

extern s32 gAudioStreamRefillBufferIndex;
extern s8 gAudioStreamPauseState;
extern s32 SND_RecvCommandReply(s32);
extern void SND_StopTimer(s32, s32, s32, s32);
extern u32 SND_GetCurrentCommandTag(void);
extern u32 SND_FlushCommand(u32);
extern void SND_WaitForCommandProc(u32);

void AudioStream_ProcessPause(void)
{
    u32 commandTag;
    s32 i;

    if (gAudioStreamRefillBufferIndex != 0) {
        return;
    }
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    SND_StopTimer(3, 0, 1, 0);
    commandTag = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(commandTag);
    gAudioStreamPauseState = 2;
}
