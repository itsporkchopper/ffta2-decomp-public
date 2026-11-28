#include "types.h"
extern const char gScriptBuiltinSelectUnitAboveOrderLeaderWhenNonzeroArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetCurrentUnitReadinessAboveOrderLeader(void);
s32 ScriptBuiltin_SelectUnitAboveOrderLeaderWhenNonzero(void *s, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinSelectUnitAboveOrderLeaderWhenNonzeroArgumentFormat, &a);
    if (a != 0) Battle_SetCurrentUnitReadinessAboveOrderLeader();
    return 2;
}
