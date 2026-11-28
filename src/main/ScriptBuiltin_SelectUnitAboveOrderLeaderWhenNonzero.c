#include "types.h"
extern const char gScriptBuiltinSelectUnitAboveOrderLeaderWhenNonzeroArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetCurrentUnitReadinessAboveOrderLeader(void);
s32 ScriptBuiltin_SelectUnitAboveOrderLeaderWhenNonzero(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSelectUnitAboveOrderLeaderWhenNonzeroArgumentFormat, &a);
    if (a != 0) Battle_SetCurrentUnitReadinessAboveOrderLeader();
    return 2;
}
