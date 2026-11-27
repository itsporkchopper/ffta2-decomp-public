#include "types.h"
extern s32 gBattleTileSearchQueueAndWorkerStack;
extern s32 List_Remove();
void Battle_RemoveTileSearchRequestFromQueue(s32 a)
{
    if (gBattleTileSearchQueueAndWorkerStack == 0) return;
    gBattleTileSearchQueueAndWorkerStack = List_Remove(gBattleTileSearchQueueAndWorkerStack, a);
}
