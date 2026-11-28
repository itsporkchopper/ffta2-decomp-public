#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinCreateTwoNumberWindowArgumentFormat[];
extern void UiWindow_CreateNumberPair(s32, s32);
s32 ScriptBuiltin_CreateTwoNumberWindow(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinCreateTwoNumberWindowArgumentFormat, &a, &b);
    UiWindow_CreateNumberPair((u8)a, (u8)b);
    return 2;
}
