#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeGetUnitMovementSurfaceHeightArgumentFormat[];
extern s32 Unit_GetBattleSlotProperty(s32, s32);
extern s32 Map_GetMovementSurfaceHeight(s32, s32, s32);
s32 BattleScriptNative_GetUnitMovementSurfaceHeight(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    s32 b, c, a;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetUnitMovementSurfaceHeightArgumentFormat, &a, &b, &c);
    *(s32 *)(vmView + 0x208) = Map_GetMovementSurfaceHeight((s16)b, (s16)c, Unit_GetBattleSlotProperty(a, 0x45));
    return 2;
}
