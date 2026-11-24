#include "types.h"

extern s8 gAudioStreamPauseState;

BOOL AudioStream_IsPaused(void)
{
    if (gAudioStreamPauseState == 2) {
        return 1;
    }
    return 0;
}
