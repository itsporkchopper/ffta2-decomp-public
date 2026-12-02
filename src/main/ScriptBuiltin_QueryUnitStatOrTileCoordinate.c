#include "script_vm.h"
extern u8 gScriptBuiltinQueryUnitStatOrTileCoordinateArgumentFormatStorage[];
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
s32 ScriptBuiltin_QueryUnitStatOrTileCoordinate(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueryUnitStatOrTileCoordinateArgumentFormatStorage, &x, &y);
    switch (y) {
    case 0: vmView->intResult = Unit_GetProperty(x, 0x1d); break;
    case 1: vmView->intResult = Unit_GetProperty(x, 0x1e); break;
    case 2: vmView->intResult = Unit_GetBattleSlotProperty(x, 0x2e); break;
    case 3: vmView->intResult = Unit_GetBattleSlotProperty(x, 0x2f); break;
    }
    return 2;
}
