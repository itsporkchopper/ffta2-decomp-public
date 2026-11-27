#include "types.h"
typedef struct N { u8 pad[0x18]; u32 f18; void (*f1c)(struct N *); } N;
extern N *gBattleTileSearchQueueAndWorkerStack;
extern void Battle_BuildTileSearchCostGrid(N *);
extern void Battle_RemoveTileSearchRequestFromQueue(N *);
void Battle_ProcessTileSearchRequestQueue(void)
{
    goto cond;
body:
    gBattleTileSearchQueueAndWorkerStack->f18 |= 4;
    Battle_BuildTileSearchCostGrid(gBattleTileSearchQueueAndWorkerStack);
    gBattleTileSearchQueueAndWorkerStack->f18 |= 1;
    gBattleTileSearchQueueAndWorkerStack->f18 &= ~4;
    if (gBattleTileSearchQueueAndWorkerStack->f1c != 0) gBattleTileSearchQueueAndWorkerStack->f1c(gBattleTileSearchQueueAndWorkerStack);
    Battle_RemoveTileSearchRequestFromQueue(gBattleTileSearchQueueAndWorkerStack);
cond:
    if (gBattleTileSearchQueueAndWorkerStack != 0) goto body;
}
