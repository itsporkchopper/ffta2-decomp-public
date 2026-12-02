#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 ScriptBuiltin_ReturnOneForOpcode144(void);
s32 ScriptBuiltin_SetResultOneOpcode144(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = ScriptBuiltin_ReturnOneForOpcode144();
    return 2;
}
