#include "types.h"

extern s32 data_021277ac;
extern s32 data_021277a0;
extern s32 gAudioStreamFadeTargetVolume;
extern s32 data_021277a8;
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
    data_021277ac = a;
    if (a > 0) {
        data_021277a0 = a;
        data_021277a8 = gAudioStreamVolume;
        gAudioStreamFadeTargetVolume = v;
    } else {
        gAudioStreamVolume = v;
    }
}
