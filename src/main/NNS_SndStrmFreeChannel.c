#include "types.h"
typedef struct SndStreamView { u8 pad[0x44]; u32 channelMask; u32 channelCount; } SndStreamView;
extern void NNS_SndUnlockChannel(u32 channelMask);
void NNS_SndStrmFreeChannel(SndStreamView *stream)
{
    if (stream->channelMask == 0) return;
    NNS_SndUnlockChannel(stream->channelMask);
    stream->channelMask = 0;
    stream->channelCount = 0;
}
