#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinSetPrimaryTextArgumentOpcode162ArgumentFormat[];
extern void Text_SetPrimaryArgument(s32);
s32 ScriptBuiltin_SetPrimaryTextArgumentOpcode162(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSetPrimaryTextArgumentOpcode162ArgumentFormat, &a);
    Text_SetPrimaryArgument(a);
    return 2;
}
