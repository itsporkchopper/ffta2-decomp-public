#include "types.h"
typedef struct { u8 p[0xa]; u16 h; } G;
typedef struct { u32 b : 1; } F;
extern G *gBattleCurrentUnitAiRuntime;
extern F gBattleUnitAiScriptWorkerQueueHandleStorage;
extern void Battle_RunUnitAiScriptWorker();
extern void Battle_MarkUnitAiScriptWorkerComplete();
extern s32 CallbackQueue_IsHandlePending(u32 w);
extern s32 CallbackQueue_CountPendingEntries(s32 a);
extern u32 CallbackQueue_Enqueue(void *a, s32 b, s32 c, void *d);
void Battle_QueueUnitAiScriptWorker(void)
{
    volatile u32 t;
    u32 rr;
    u32 bb;
    if (gBattleCurrentUnitAiRuntime == 0) return;
    if (gBattleCurrentUnitAiRuntime->h & 2) return;
    if (gBattleCurrentUnitAiRuntime->h & 1) return;
    if (gBattleUnitAiScriptWorkerQueueHandleStorage.b) {
        if (CallbackQueue_IsHandlePending(*(u32 *)&gBattleUnitAiScriptWorkerQueueHandleStorage) != 0) return;
    }
    if (CallbackQueue_CountPendingEntries(0) >= 0x20) return;
    rr = CallbackQueue_Enqueue(Battle_RunUnitAiScriptWorker, 0, 0, Battle_MarkUnitAiScriptWorkerComplete);
    t = rr;
    *(u32 *)&gBattleUnitAiScriptWorkerQueueHandleStorage = rr;
}
