#include "types.h"
extern const char data_0211c664[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_SetCurrentUnitReadinessAboveOrderLeader(void);
s32 ScriptBuiltin_SelectUnitAboveOrderLeaderWhenNonzero(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c664, &a);
    if (a != 0) Battle_SetCurrentUnitReadinessAboveOrderLeader();
    return 2;
}
