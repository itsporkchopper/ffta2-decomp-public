#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetFirstNumberPairValueArgumentFormat[];
extern void UiWindow_SetFirstNumberPairValue(s32);
s32 ScriptBuiltin_SetFirstNumberPairValue(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetFirstNumberPairValueArgumentFormat, &a);
    UiWindow_SetFirstNumberPairValue((u8)a);
    return 2;
}
