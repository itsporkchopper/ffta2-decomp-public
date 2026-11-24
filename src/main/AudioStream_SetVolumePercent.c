#include "types.h"

extern void AudioStream_FadeVolumePercent(s32, s32);

void AudioStream_SetVolumePercent(s32 a)
{
    AudioStream_FadeVolumePercent(0, a);
}
