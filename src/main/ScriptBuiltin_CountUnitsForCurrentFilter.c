#include "types.h"
#include "script_vm.h"
extern s32 UnitList_GetSavedSceneFilterMask(void);
extern s32 UnitList_CollectUnits(s32, s32, s32, s32);
s32 ScriptBuiltin_CountUnitsForCurrentFilter(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = UnitList_CollectUnits(UnitList_GetSavedSceneFilterMask(), 0, 0, 0x18);
    return 2;
}
