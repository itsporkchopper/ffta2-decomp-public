#include "types.h"

extern u32 gAudioStreamBuffer;
extern u32 gAudioStreamHeader;

extern u32 Mem_AllocFromHeap(u32 a, s32 b, u32 c, s32 d);

void AudioStream_AllocBuffers(void)
{
    gAudioStreamBuffer = Mem_AllocFromHeap(1, 0x3480, 3, 0);
    gAudioStreamHeader = Mem_AllocFromHeap(1, 0x4c, 3, 0);
}
