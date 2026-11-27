#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char gScriptBuiltinDiscardArgumentAndReturnZeroFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_DiscardArgumentAndReturnZero(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gScriptBuiltinDiscardArgumentAndReturnZeroFormat, &a);
    s->f208 = 0;
    return 2;
}
