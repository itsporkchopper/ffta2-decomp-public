#include "types.h"
#include "script_vm.h"
extern s32 MenuGraphics_FindNextUnmarkedUnitStripUnit(void);
s32 ScriptBuiltin_GetNextUnmarkedUnitStripUnit(void *vmContext, u32 functionId)
{
    ScriptVm *scriptContext = vmContext;
    scriptContext->intResult = MenuGraphics_FindNextUnmarkedUnitStripUnit();
    return 2;
}
