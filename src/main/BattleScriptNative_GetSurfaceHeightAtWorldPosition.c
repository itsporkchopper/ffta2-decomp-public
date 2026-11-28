#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeGetSurfaceHeightAtWorldPositionArgumentFormat[];
extern s32 Map_GetSurfaceHeightAtWorldPosition(s16, s16);
typedef struct { u8 pad[0x208]; s32 f208; } S;
s32 BattleScriptNative_GetSurfaceHeightAtWorldPosition(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetSurfaceHeightAtWorldPositionArgumentFormat, &a, &b);
    vmView->f208 = Map_GetSurfaceHeightAtWorldPosition(a, b);
    return 2;
}
