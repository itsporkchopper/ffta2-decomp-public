#include "types.h"
#include "script_vm.h"
typedef struct { u32 a, program; } BattleCalcProgramSlot;
typedef struct { BattleCalcProgramSlot e[5]; u8 pad[0x10]; ScriptVm *scriptVm; } BattleCalcContext;
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 BattleCalc_DispatchNative(void *vmContext, u32 msg);
s32 BattleCalc_CallFunction(BattleCalcContext *calculationContext, s32 programIndex, s32 functionId, u32 fmt, ...)
{
    char *ap = (char *)((u32)&fmt & ~3) + 4;
    if (programIndex == 2) MI_CpuFill8((u8 *)calculationContext + 0x60, 0, 0x20);
    ScriptVm_BindProgram(calculationContext->scriptVm, calculationContext->e[programIndex].program, 0x100, BattleCalc_DispatchNative);
    ScriptVm_PushArgumentsV(calculationContext->scriptVm, fmt, &ap);
    return ScriptVm_CallFunction(calculationContext->scriptVm, functionId, 0);
}
