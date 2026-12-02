#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 Battle_GetEntryUnitPlacementLimit(void);
s32 ScriptBuiltin_GetEntryUnitPlacementLimit(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = Battle_GetEntryUnitPlacementLimit();
    return 2;
}
