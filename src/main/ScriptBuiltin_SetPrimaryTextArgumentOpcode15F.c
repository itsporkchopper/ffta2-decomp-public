#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetPrimaryTextArgumentOpcode15FArgumentFormat[];
extern void Text_SetPrimaryArgument(s32);
s32 ScriptBuiltin_SetPrimaryTextArgumentOpcode15F(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetPrimaryTextArgumentOpcode15FArgumentFormat, &a);
    Text_SetPrimaryArgument(a);
    return 2;
}
