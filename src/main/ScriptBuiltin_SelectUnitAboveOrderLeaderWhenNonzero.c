#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSelectUnitAboveOrderLeaderWhenNonzeroArgumentFormat[];
extern void Battle_SetCurrentUnitReadinessAboveOrderLeader(s32 unit);
s32 ScriptBuiltin_SelectUnitAboveOrderLeaderWhenNonzero(void *vm, u32 functionId)
{
    s32 unit;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSelectUnitAboveOrderLeaderWhenNonzeroArgumentFormat, &unit);
    if (unit != 0) Battle_SetCurrentUnitReadinessAboveOrderLeader(unit);
    return 2;
}
