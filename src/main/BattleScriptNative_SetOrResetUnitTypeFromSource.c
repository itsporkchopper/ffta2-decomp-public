#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dde4[];
extern void func_020989b0(s32, s32);
extern void func_02098bf8(s32, s32);
s32 BattleScriptNative_SetOrResetUnitTypeFromSource(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211dde4, &a, &b);
    if (b != 0) func_020989b0(a, b); else func_02098bf8(a, b);
    return 2;
}
