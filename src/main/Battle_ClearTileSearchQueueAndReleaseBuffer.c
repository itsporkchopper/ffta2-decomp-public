#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G gBattleTileSearchQueueAndWorkerStack;
extern void Battle_RemoveTileSearchRequestFromQueue(void);
extern void Mem_Free(u32);
void Battle_ClearTileSearchQueueAndReleaseBuffer(void)
{
    goto cond;
body:
    Battle_RemoveTileSearchRequestFromQueue();
cond:
    if (gBattleTileSearchQueueAndWorkerStack.f0 != 0) goto body;
    if (gBattleTileSearchQueueAndWorkerStack.f4 == 0) return;
    Mem_Free(gBattleTileSearchQueueAndWorkerStack.f4);
    gBattleTileSearchQueueAndWorkerStack.f4 = 0;
}
