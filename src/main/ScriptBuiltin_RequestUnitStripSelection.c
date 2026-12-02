#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinRequestUnitStripSelectionArgumentFormat[];
extern s32 MenuGraphics_RequestUnitSelection(s32 requestedUnit);
s32 ScriptBuiltin_RequestUnitStripSelection(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    s32 requestedUnit;
    ScriptVm_ReadArguments(self, gScriptBuiltinRequestUnitStripSelectionArgumentFormat, &requestedUnit);
    if (requestedUnit != 0) self->intResult = MenuGraphics_RequestUnitSelection(requestedUnit);
    return 2;
}
