#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeDiscardArgumentArgumentFormat[];
s32 BattleScriptNative_DiscardArgument(void *s, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(s, gBattleScriptNativeDiscardArgumentArgumentFormat, &a);
    return 2;
}
