#include "types.h"
extern struct { u32 backingBase; u32 currentBuffer; u32 capacityBytes; } gRenderScratchBufferState;
extern void MI_CpuFill8(void *, s32, s32);
extern void Mem_FreeThunk(u32);
void RenderScratch_Shutdown(void)
{
    if (gRenderScratchBufferState.backingBase != 0) Mem_FreeThunk(gRenderScratchBufferState.backingBase);
    MI_CpuFill8(&gRenderScratchBufferState, 0, 0xc);
}
