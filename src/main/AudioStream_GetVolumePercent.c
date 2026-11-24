#include "types.h"

extern s32 data_021277b4;

s32 AudioStream_GetVolumePercent(void)
{
    return (data_021277b4 * 100 / 127) / 10000;
}
