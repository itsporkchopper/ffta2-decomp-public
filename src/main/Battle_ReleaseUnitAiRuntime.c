#include "types.h"
typedef struct { u8 pad[0xc93c]; s8 f; } B;
typedef struct { u32 f0 : 1; } F;
typedef struct { u8 pad[0xc]; s32 fc; s32 f10; s32 f14; s32 f18; s32 f1c; s32 f20; } G;
typedef struct { G *p; G *q; } P;
extern F gBattleUnitAiScriptWorkerQueueHandleStorage;
extern P data_02131168;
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
    if (data_02131168.p != 0) {
        if (data_02131168.p->fc != 0) FileEntry_Close(data_02131168.p->fc);
        if (data_02131168.p->f10 != 0) Mem_Free((void *)data_02131168.p->f10);
        if (data_02131168.p->f20 != 0) ScriptVm_Destroy(data_02131168.p->f20);
        if (data_02131168.p->f18 != 0) Mem_Free((void *)data_02131168.p->f18);
        if (data_02131168.p->f14 != 0) Mem_Free((void *)data_02131168.p->f14);
        if (data_02131168.p->f1c != 0) Mem_Free((void *)data_02131168.p->f1c);
        Mem_Free(data_02131168.p);
        data_02131168.p = 0;
        Battle_GetContext()->f--;
    }
    if (data_02131168.q != 0) {
        data_02131168.p = data_02131168.q;
        data_02131168.q = 0;
        Battle_ReleaseUnitAiRuntime();
    }
    data_02131168.q = 0;
}
