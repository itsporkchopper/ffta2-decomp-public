#include "types.h"
#include "map_projection.h"
#include "script_vm.h"
extern const char gBattleScriptNativeGetTileSurfaceWorldPositionArgumentFormat[];
s32 BattleScriptNative_GetTileSurfaceWorldPosition(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 tileX, tileY;
    s32 *worldXOut, *worldHeightOut, *worldZOut;
    s16 x, y, z;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetTileSurfaceWorldPositionArgumentFormat, &tileX, &tileY, &worldXOut, &worldHeightOut, &worldZOut);
    vmView->intResult = Map_GetTileSurfaceWorldPosition(&x, &y, &z, (u8)tileX, (u8)tileY);
    *worldXOut = x;
    *worldHeightOut = y;
    *worldZOut = z;
    return 2;
}
