#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinCreateTwoNumberWindowArgumentFormat[];
extern void UiWindow_CreateNumberPair(s32, s32);
s32 ScriptBuiltin_CreateTwoNumberWindow(void *vmContext, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinCreateTwoNumberWindowArgumentFormat, &a, &b);
    UiWindow_CreateNumberPair((u8)a, (u8)b);
    return 2;
}
