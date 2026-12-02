#include "types.h"
#include "map_projection.h"
#include "script_vm.h"
extern const char gBattleScriptNativeGetSurfaceHeightAtWorldPositionArgumentFormat[];
s32 BattleScriptNative_GetSurfaceHeightAtWorldPosition(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetSurfaceHeightAtWorldPositionArgumentFormat, &a, &b);
    vmView->intResult = Map_GetSurfaceHeightAtWorldPosition((s16)a, (s16)b);
    return 2;
}
