#include "types.h"
extern u8 gScriptBuiltinQueryUnitStatOrTileCoordinateArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(u8 *o, u8 *fmt, u32 *p, u32 *q);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 Unit_GetBattleSlotProperty(u32 a, u32 b);
s32 ScriptBuiltin_QueryUnitStatOrTileCoordinate(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    u32 x, y;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinQueryUnitStatOrTileCoordinateArgumentFormatStorage, &x, &y);
    switch (y) {
    case 0: *(u32 *)(vmView + 0x208) = Unit_GetProperty(x, 0x1d); break;
    case 1: *(u32 *)(vmView + 0x208) = Unit_GetProperty(x, 0x1e); break;
    case 2: *(u32 *)(vmView + 0x208) = Unit_GetBattleSlotProperty(x, 0x2e); break;
    case 3: *(u32 *)(vmView + 0x208) = Unit_GetBattleSlotProperty(x, 0x2f); break;
    }
    return 2;
}
