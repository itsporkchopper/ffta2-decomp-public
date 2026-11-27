#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
typedef struct { u32 b0 : 1; } F;
extern G gBattleTileSearchQueueAndWorkerStack;
extern F gBattleTileSearchWorkerQueueHandleStorage;
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
void Battle_InitializeTileSearchQueueAndBuffer(void)
{
    gBattleTileSearchQueueAndWorkerStack.f4 = (u32)Mem_AllocFromHeap(6, 0x1000, 4, 0);
    MI_CpuFill8((void *)gBattleTileSearchQueueAndWorkerStack.f4, 0xff, 0x1000);
    gBattleTileSearchQueueAndWorkerStack.f0 = 0;
    gBattleTileSearchWorkerQueueHandleStorage.b0 = 0;
}
