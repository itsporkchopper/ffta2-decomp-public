#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad[0x1c];
} E;

extern E gNnsPlayerAllocatableChannelMaskView[];

void NNS_SndPlayerSetAllocatableChannel(u32 i, u32 v)
{
    gNnsPlayerAllocatableChannelMaskView[i].f0 = v;
}
