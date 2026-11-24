#include "types.h"

extern u32 gAudioStreamInitialized;
extern u8 gAudioStreamThread[];
extern void func_0201e408(u8 *p);

void AudioStream_YieldToThread(void)
{
    if (gAudioStreamInitialized == 0) {
        return;
    }
    func_0201e408(gAudioStreamThread);
}
