#include "types.h"
extern const char gScriptBuiltinApplyWorkingEntryAnimationsArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_ApplyWorkingEntryAnimations(s32, s32);
s32 ScriptBuiltin_ApplyWorkingEntryAnimations(void *s, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinApplyWorkingEntryAnimationsArgumentFormat, &a);
    Battle_ApplyWorkingEntryAnimations(a, 0);
    return 2;
}
