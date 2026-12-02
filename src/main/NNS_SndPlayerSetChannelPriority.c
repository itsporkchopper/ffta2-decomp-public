#include "types.h"

extern void SND_SetPlayerChannelPriority(u32 playerId, u32 channelPriority);

void NNS_SndPlayerSetChannelPriority(u8 **handle, u32 channelPriority)
{
    if (((void *volatile *)handle)[0] == 0) {
        return;
    }
    SND_SetPlayerChannelPriority(handle[0][0x3c], channelPriority);
}
