#include "types.h"
#include "script_vm.h"
extern s32 Battle_HasPendingCurrentUnitSet(void);
s32 ScriptBuiltin_HasPendingCurrentUnitSet(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = Battle_HasPendingCurrentUnitSet();
    return 2;
}
