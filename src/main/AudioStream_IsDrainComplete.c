#include "types.h"

extern s8 gAudioStreamDrainCountdown;

BOOL AudioStream_IsDrainComplete(void)
{
    return gAudioStreamDrainCountdown == 1;
}
