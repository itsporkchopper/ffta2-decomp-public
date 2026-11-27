#include "types.h"
extern const char data_0211c680[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_ApplyWorkingEntryAnimations(s32, s32);
s32 ScriptBuiltin_ApplyWorkingEntryAnimations(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c680, &a);
    Battle_ApplyWorkingEntryAnimations(a, 0);
    return 2;
}
