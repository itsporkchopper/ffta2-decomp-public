#include "types.h"
#include "script_vm.h"
extern s32 MenuGraphics_GetSelectedUnit(void);
s32 ScriptBuiltin_GetMenuSelectedUnit(void *vmContext, u32 functionId)
{
    ScriptVm *self = vmContext;
    self->intResult = MenuGraphics_GetSelectedUnit();
    return 2;
}
