#include "types.h"

extern u8 gAudioStreamDrainCountdown;

void AudioStream_RequestDrain(void)
{
    gAudioStreamDrainCountdown = 3;
}
