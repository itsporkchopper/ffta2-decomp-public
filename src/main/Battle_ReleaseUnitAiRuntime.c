#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 f; } B;
typedef struct { u32 f0 : 1; } F;
typedef struct { u8 pad[0xc]; s32 fc; s32 f10; s32 f14; s32 f18; s32 f1c; s32 f20; } G;
typedef struct { G *p; G *q; } P;
extern F gBattleUnitAiScriptWorkerQueueHandleStorage;
extern P gBattleCurrentUnitAiRuntime;
extern B *Battle_GetContext(void);
extern void BattleCalc_Release(void *);
extern void CallbackQueue_CancelHeadAndRestartWorker(u32);
extern void FileEntry_Close(s32);
extern void Mem_Free(void *);
extern void ScriptVm_Destroy(s32);
void Battle_ReleaseUnitAiRuntime(void)
{
    BattleCalc_Release((u8 *)Battle_GetContext() + 0xc46c);
    if ((u32)gBattleUnitAiScriptWorkerQueueHandleStorage.f0 != 0) {
        CallbackQueue_CancelHeadAndRestartWorker(*(u32 *)&gBattleUnitAiScriptWorkerQueueHandleStorage);
        gBattleUnitAiScriptWorkerQueueHandleStorage.f0 = 0;
    }
    if (gBattleCurrentUnitAiRuntime.p != 0) {
        if (gBattleCurrentUnitAiRuntime.p->fc != 0) FileEntry_Close(gBattleCurrentUnitAiRuntime.p->fc);
        if (gBattleCurrentUnitAiRuntime.p->f10 != 0) Mem_Free((void *)gBattleCurrentUnitAiRuntime.p->f10);
        if (gBattleCurrentUnitAiRuntime.p->f20 != 0) ScriptVm_Destroy(gBattleCurrentUnitAiRuntime.p->f20);
        if (gBattleCurrentUnitAiRuntime.p->f18 != 0) Mem_Free((void *)gBattleCurrentUnitAiRuntime.p->f18);
        if (gBattleCurrentUnitAiRuntime.p->f14 != 0) Mem_Free((void *)gBattleCurrentUnitAiRuntime.p->f14);
        if (gBattleCurrentUnitAiRuntime.p->f1c != 0) Mem_Free((void *)gBattleCurrentUnitAiRuntime.p->f1c);
        Mem_Free(gBattleCurrentUnitAiRuntime.p);
        gBattleCurrentUnitAiRuntime.p = 0;
        Battle_GetContext()->f--;
    }
    if (gBattleCurrentUnitAiRuntime.q != 0) {
        gBattleCurrentUnitAiRuntime.p = gBattleCurrentUnitAiRuntime.q;
        gBattleCurrentUnitAiRuntime.q = 0;
        Battle_ReleaseUnitAiRuntime();
    }
    gBattleCurrentUnitAiRuntime.q = 0;
}
