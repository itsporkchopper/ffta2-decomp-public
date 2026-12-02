#include "script_vm.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x10]; ScriptVm *vm; u8 pad2[8]; u16 f44; s8 f46; } Q;
extern void *Mem_AllocHeap5(s32 signedSize);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern u32 *Task_Create(s32 heapId, void *entryPoint, s32 stackByteCount, s32 taskId);
extern void BattleScript_StartRuntimeLoad(void *scriptRuntime, s32 programIndex);
extern void BattleCalc_LoadResourcesTask(void);
void BattleCalc_AcquireRuntime(Q *q)
{
    s32 r5;
    q->f44 |= 1;
    q->f46 = q->f46 + 1;
    if (q->vm == 0) {
        r5 = ScriptVm_CalcContextSize(0x10, 0x100);
        q->vm = Mem_AllocHeap5(r5);
        MI_CpuFill8(q->vm, 0, r5);
        q->vm->clientContext = q;
        ScriptVm_BindProgram(q->vm, 0, 0x100, 0);
        Task_Create(0xc, BattleCalc_LoadResourcesTask, 0x400, 0xa9)[2] = (u32)q;
    }
    BattleScript_StartRuntimeLoad((u8 *)q + 0x28, 0);
}
