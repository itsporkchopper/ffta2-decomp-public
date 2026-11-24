#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; } gRenderScratchBufferState;
extern void MI_CpuFill8(void *, s32, s32);
extern u32 Mem_AllocSigned(s32, s32);
void RenderScratch_Init(void)
{
    u32 r;
    MI_CpuFill8(&gRenderScratchBufferState, 0, 0xc);
    gRenderScratchBufferState.f8 = 0x2000;
    r = Mem_AllocSigned(3, 0x2000);
    gRenderScratchBufferState.f0 = r;
    gRenderScratchBufferState.f4 = r;
}
