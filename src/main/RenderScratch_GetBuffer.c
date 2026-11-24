#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; } gRenderScratchBufferState;
u32 RenderScratch_GetBuffer(u32 a)
{
    if (a > gRenderScratchBufferState.f8) return 0;
    return gRenderScratchBufferState.f4;
}
