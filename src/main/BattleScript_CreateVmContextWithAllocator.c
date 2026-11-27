#include "types.h"
extern u32 ScriptVm_GetContextSizeForProgram(u32, u32);
extern void MI_CpuFill8(u32, u32, u32);
extern void ScriptVm_BindProgram(u32, u32, u32, void *);
extern s32 BattleScript_DispatchRuntimeGameDataOperations();
u32 BattleScript_CreateVmContextWithAllocator(u32 a, u32 (*f)(u32))
{
    u32 n = ScriptVm_GetContextSizeForProgram(a, 0x400);
    u32 r = f(n);
    MI_CpuFill8(r, 0, n);
    ScriptVm_BindProgram(r, a, 0x400, BattleScript_DispatchRuntimeGameDataOperations);
    return r;
}
