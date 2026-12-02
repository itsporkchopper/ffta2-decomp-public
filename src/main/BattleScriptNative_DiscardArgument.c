#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeDiscardArgumentArgumentFormat[];
s32 BattleScriptNative_DiscardArgument(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeDiscardArgumentArgumentFormat, &a);
    return 2;
}
