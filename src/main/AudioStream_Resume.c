#include "types.h"

extern s8 gAudioStreamPauseState;
extern s32 SND_RecvCommandReply(s32);
extern void SND_StartTimer(s32, s32, s32, s32);
extern u32 SND_FlushCommand(u32);

void AudioStream_Resume(void)
{
    s32 i = 0;

    while (SND_RecvCommandReply(i) != 0) {
    }
    SND_StartTimer(3, 0, 1, 0);
    SND_FlushCommand(0);
    gAudioStreamPauseState = 0;
}
