#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinApplyWorkingEntryAnimationsArgumentFormat[];
extern void Battle_ApplyWorkingEntryAnimations(s32, s32);
s32 ScriptBuiltin_ApplyWorkingEntryAnimations(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinApplyWorkingEntryAnimationsArgumentFormat, &a);
    Battle_ApplyWorkingEntryAnimations(a, 0);
    return 2;
}
