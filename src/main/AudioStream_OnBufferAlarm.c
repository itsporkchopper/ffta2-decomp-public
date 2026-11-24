#include "types.h"

extern s32 data_021277e8;

void AudioStream_OnBufferAlarm(void)
{
    data_021277e8 = (data_021277e8 + 1) & 1;
}
