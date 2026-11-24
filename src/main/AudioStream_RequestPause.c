#include "types.h"

extern s8 gAudioStreamPauseState;

void AudioStream_RequestPause(void)
{
    if (gAudioStreamPauseState == 0) {
        gAudioStreamPauseState = 1;
    }
}
