#include "types.h"
#include "script_vm.h"
extern void MI_CpuFill8(u32, u32, u32);
extern s32 BattleScript_DispatchRuntimeGameDataOperations(void *vmContext, u32 messageId);
ScriptVm *BattleScript_CreateVmContextWithAllocator(u32 a, u32 (*f)(u32))
{
    u32 n = ScriptVm_GetContextSizeForProgram(a, 0x400);
    ScriptVm *r = (ScriptVm *)f(n);
    MI_CpuFill8((u32)r, 0, n);
    ScriptVm_BindProgram(r, a, 0x400, BattleScript_DispatchRuntimeGameDataOperations);
    return r;
}
