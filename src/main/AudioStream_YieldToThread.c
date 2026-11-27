#include "types.h"

extern u32 gAudioStreamInitialized;
extern u8 gAudioStreamThread[];
extern void Thread_YieldToThread(u8 *p);

void AudioStream_YieldToThread(void)
{
    if (gAudioStreamInitialized == 0) {
        return;
    }
    Thread_YieldToThread(gAudioStreamThread);
}
