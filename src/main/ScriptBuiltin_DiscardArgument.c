#include "types.h"
extern const char gScriptBuiltinDiscardArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_DiscardArgument(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinDiscardArgumentFormat, &a);
    return 2;
}
