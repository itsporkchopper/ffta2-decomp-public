#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinGetSceneUnitNameSourceCodeArgumentFormat[];
extern s32 EventScript_SelectSceneUnitNameSourceCode(s32);
s32 ScriptBuiltin_GetSceneUnitNameSourceCode(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetSceneUnitNameSourceCodeArgumentFormat, &a);
    vmView->intResult = EventScript_SelectSceneUnitNameSourceCode((u8)a);
    return 2;
}
