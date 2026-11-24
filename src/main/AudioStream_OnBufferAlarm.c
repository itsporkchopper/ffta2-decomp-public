#include "types.h"

extern s32 gAudioStreamAlarmBufferIndex;

void AudioStream_OnBufferAlarm(void)
{
    gAudioStreamAlarmBufferIndex = (gAudioStreamAlarmBufferIndex + 1) & 1;
}
