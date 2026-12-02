#include "types.h"

typedef struct {
    u32 allocatableChannels;
    u32 f4;
    u8 pad[0x1c];
} PlayerEntry;

extern PlayerEntry gNnsPlayerAllocatableChannelMaskView[];

void NNS_SndPlayerSetAllocatableChannel(u32 playerIndex, u32 allocatableChannels)
{
    gNnsPlayerAllocatableChannelMaskView[playerIndex].allocatableChannels = allocatableChannels;
}
