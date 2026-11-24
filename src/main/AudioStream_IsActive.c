#include "types.h"

extern s8 gAudioStreamActive;

BOOL AudioStream_IsActive(void)
{
    if (gAudioStreamActive != 0) {
        return 1;
    }
    return 0;
}
