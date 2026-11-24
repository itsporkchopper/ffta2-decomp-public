#include "types.h"
extern struct { u32 backingBase; u32 currentBuffer; u32 capacityBytes; } gRenderScratchBufferState;
u32 RenderScratch_GetBuffer(u32 requiredBytes)
{
    if (requiredBytes > gRenderScratchBufferState.capacityBytes) return 0;
    return gRenderScratchBufferState.currentBuffer;
}
