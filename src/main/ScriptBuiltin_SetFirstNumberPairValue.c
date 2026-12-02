#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetFirstNumberPairValueArgumentFormat[];
extern void UiWindow_SetFirstNumberPairValue(s32);
s32 ScriptBuiltin_SetFirstNumberPairValue(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetFirstNumberPairValueArgumentFormat, &a);
    UiWindow_SetFirstNumberPairValue((u8)a);
    return 2;
}
