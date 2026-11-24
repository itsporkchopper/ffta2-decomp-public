#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; } gRenderScratchBufferState;
extern void MI_CpuFill8(void *, s32, s32);
extern void Mem_FreeThunk(u32);
void RenderScratch_Shutdown(void)
{
    if (gRenderScratchBufferState.f0 != 0) Mem_FreeThunk(gRenderScratchBufferState.f0);
    MI_CpuFill8(&gRenderScratchBufferState, 0, 0xc);
}
