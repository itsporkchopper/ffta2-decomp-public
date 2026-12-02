#include "types.h"

extern u8 gUiObjectRegistry[];
extern struct { u32 pad; void *objectPool; } gUiObjectPoolAndSavedRenderCounters;
extern void MI_CpuFill8(void *destination, s32 fillValue, u32 byteCount);
extern void *Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);

void UiObj_InitRegistryAndPool(void)
{
    MI_CpuFill8(gUiObjectRegistry, 0, 0xe4);
    gUiObjectPoolAndSavedRenderCounters.objectPool = Mem_AllocFromHeap(3, 0x1500, 2, 1);
    MI_CpuFill8(gUiObjectPoolAndSavedRenderCounters.objectPool, 0, 0x1500);
}
