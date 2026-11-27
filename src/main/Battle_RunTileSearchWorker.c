#include "types.h"
typedef struct { u32 f0; u32 f4; } G;
extern G gBattleTileSearchQueueAndWorkerStack;
extern void Battle_ProcessTileSearchRequestQueue(void);
extern void Thread_CallWithTemporaryStack(void *, u32, s32, s32, s32, s32, s32);
void Battle_RunTileSearchWorker(s32 a)
{
    Thread_CallWithTemporaryStack(Battle_ProcessTileSearchRequestQueue, gBattleTileSearchQueueAndWorkerStack.f4, 0x1000, a, 0, 0, 0);
}
