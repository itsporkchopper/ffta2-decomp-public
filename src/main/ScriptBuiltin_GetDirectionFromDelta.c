#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char gScriptBuiltinGetDirectionFromDeltaArgumentFormat[];
extern s32 Dir_FromDelta(s8, s8);
s32 ScriptBuiltin_GetDirectionFromDelta(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetDirectionFromDeltaArgumentFormat, &a, &b);
    vmView->f208 = Dir_FromDelta(a, b);
    return 2;
}
