#include "types.h"

extern u32 gAudioStreamInitialized;
extern u8 gAudioStreamThread[];
extern void OS_WakeupThreadDirect(u8 *p);

void AudioStream_WakeThread(void)
{
    if (gAudioStreamInitialized == 0) {
        return;
    }
    OS_WakeupThreadDirect(gAudioStreamThread);
}
