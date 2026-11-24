#include "types.h"

extern s8 gAudioStreamActive;
extern s32 gAudioStreamFadeStepsRemaining;
extern s32 gAudioStreamFadeStartVolume;
extern s32 gAudioStreamFadeStepCount;
extern s32 gAudioStreamFadeTargetVolume;
extern s32 gAudioStreamVolume;
extern s32 gAudioStreamAppliedVolume;
extern s32 SND_RecvCommandReply(s32);
extern void SND_SetChannelVolume(s32, s32, s32);
extern u32 SND_FlushCommand(u32);

void AudioStream_UpdateVolumeFade(void)
{
    s32 n;
    s32 i;

    if (gAudioStreamActive == 0) {
        return;
    }
    n = gAudioStreamFadeStepsRemaining;
    if (n > 0) {
        n = n - 1;
        gAudioStreamFadeStepsRemaining = n;
        if (n > 0) {
            s32 base = gAudioStreamFadeStartVolume;
            gAudioStreamVolume = base + ((gAudioStreamFadeStepCount - n) * (gAudioStreamFadeTargetVolume - base)) / gAudioStreamFadeStepCount;
        } else {
            gAudioStreamVolume = gAudioStreamFadeTargetVolume;
        }
    }
    if (gAudioStreamAppliedVolume == gAudioStreamVolume) {
        return;
    }
    gAudioStreamAppliedVolume = gAudioStreamVolume;
    i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    SND_SetChannelVolume(3, gAudioStreamVolume / 10000, 0);
    SND_FlushCommand(0);
}
