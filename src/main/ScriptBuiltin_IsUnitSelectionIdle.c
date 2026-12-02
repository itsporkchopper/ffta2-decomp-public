#include "types.h"
#include "script_vm.h"
extern s32 UnitSelection_IsIdle(void);
s32 ScriptBuiltin_IsUnitSelectionIdle(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = UnitSelection_IsIdle();
    return 2;
}
