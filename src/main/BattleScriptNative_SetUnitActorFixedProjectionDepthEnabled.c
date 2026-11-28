#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetUnitActorFixedProjectionDepthEnabledArgumentFormatStorage[];
extern u8 *Battle_GetContext(void);
extern u8 *UnitActor_FindByUnit(u8 *, s32);
extern s32 SpriteInstance_ForceProjectedDepthTo3968(u8 *);
s32 BattleScriptNative_SetUnitActorFixedProjectionDepthEnabled(void *vm, u32 functionId)
{
    s32 a, b;
    u8 *e;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorFixedProjectionDepthEnabledArgumentFormatStorage, &a, &b);
    e = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (e != 0) {
        *(void **)(e + 0x68) = b != 0 ? (void *)SpriteInstance_ForceProjectedDepthTo3968 : 0;
    }
    return 2;
}
