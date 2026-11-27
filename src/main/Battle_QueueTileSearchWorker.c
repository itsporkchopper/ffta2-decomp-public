#include "types.h"
typedef struct { u32 f0 : 1; } F;
extern s32 gBattleTileSearchQueueAndWorkerStack;
extern F data_0212ef1c;
extern s32 CallbackQueue_IsHandlePending();
extern s32 CallbackQueue_CountPendingEntries();
extern s32 CallbackQueue_Enqueue();
extern void Battle_RunTileSearchWorker();
extern void Battle_NoopTileSearchCompletionCallback();
void Battle_QueueTileSearchWorker(void)
{
    volatile s32 t;
    s32 r;
    if (gBattleTileSearchQueueAndWorkerStack == 0) return;
    if (data_0212ef1c.f0 != 0) {
        if (CallbackQueue_IsHandlePending(data_0212ef1c) != 0) return;
    }
    data_0212ef1c.f0 = 0;
    if (CallbackQueue_CountPendingEntries(1) >= 0x20) return;
    r = CallbackQueue_Enqueue(Battle_RunTileSearchWorker, 1, 0, Battle_NoopTileSearchCompletionCallback);
    t = r;
    *(s32 *)&data_0212ef1c = r;
}
