#include "types.h"
extern struct { u32 backingBase; u32 currentBuffer; u32 capacityBytes; } gRenderScratchBufferState;
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Mem_AllocSigned(s32, s32);
void RenderScratch_Init(void)
{
    u32 buffer;
    MI_CpuFill8(&gRenderScratchBufferState, 0, 0xc);
    gRenderScratchBufferState.capacityBytes = 0x2000;
    buffer = Mem_AllocSigned(3, 0x2000);
    gRenderScratchBufferState.backingBase = buffer;
    gRenderScratchBufferState.currentBuffer = buffer;
}
