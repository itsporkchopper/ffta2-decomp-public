#include "types.h"

extern s32 gAudioStreamFadeStepsRemaining;
extern s32 gAudioStreamFadeStepCount;
extern s32 gAudioStreamFadeTargetVolume;
extern s32 gAudioStreamFadeStartVolume;
extern s32 gAudioStreamVolume;

void AudioStream_FadeVolumePercent(s32 a, s32 b)
{
    s32 v = b * 0x1360f0 / 100;

    if (v > 0x1360f0) {
        v = 0x1360f0;
    }
    if (v < 0) {
        v = 0;
    }
    gAudioStreamFadeStepsRemaining = a;
    if (a > 0) {
        gAudioStreamFadeStepCount = a;
        gAudioStreamFadeStartVolume = gAudioStreamVolume;
        gAudioStreamFadeTargetVolume = v;
    } else {
        gAudioStreamVolume = v;
    }
}
