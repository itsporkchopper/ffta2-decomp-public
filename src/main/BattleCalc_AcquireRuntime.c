#include "types.h"
typedef struct { u32 a, b; } E;
typedef struct { E e[5]; u8 pad[0x10]; u32 f38; u8 pad2[8]; u16 f44; s8 f46; } Q;
extern void *ScriptVm_CalcContextSize(s32 a, s32 b);
extern void *Mem_AllocHeap5(void *a);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void ScriptVm_BindProgram(u32 a, s32 b, s32 c, s32 d);
extern u32 *Task_Create(s32 a, void *b, s32 c, s32 d);
extern void BattleScript_StartRuntimeLoad(void *a, s32 b);
extern void BattleCalc_LoadResourcesTask(void);
void BattleCalc_AcquireRuntime(Q *q)
{
    void *r5;
    q->f44 |= 1;
    q->f46 = q->f46 + 1;
    if (q->f38 == 0) {
        r5 = ScriptVm_CalcContextSize(0x10, 0x100);
        q->f38 = (u32)Mem_AllocHeap5(r5);
        MI_CpuFill8((void *)q->f38, 0, (s32)r5);
        *(Q **)(q->f38 + 0x2d0) = q;
        ScriptVm_BindProgram(q->f38, 0, 0x100, 0);
        Task_Create(0xc, BattleCalc_LoadResourcesTask, 0x400, 0xa9)[2] = (u32)q;
    }
    BattleScript_StartRuntimeLoad((u8 *)q + 0x28, 0);
}
