#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 ScriptBuiltin_ReturnZeroForOpcode143(void);
s32 ScriptBuiltin_SetResultZeroOpcode143(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = ScriptBuiltin_ReturnZeroForOpcode143();
    return 2;
}
