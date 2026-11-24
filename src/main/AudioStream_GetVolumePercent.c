#include "types.h"

extern s32 gAudioStreamVolume;

s32 AudioStream_GetVolumePercent(void)
{
    return (gAudioStreamVolume * 100 / 127) / 10000;
}
