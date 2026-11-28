#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetUnitActorAnimationStepModeArgumentFormat[];
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_FindByUnit(u8 *, s32);
extern void UnitActorManager_SetDoubleAnimationStepEnabled(u8 *, s32, s32);
extern void UnitActorManager_SetAlternateFrameAnimationStepEnabled(u8 *, s32, s32);
s32 BattleScriptNative_SetUnitActorAnimationStepMode(void *vm, u32 functionId)
{
    s32 a, b;
    s32 e;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetUnitActorAnimationStepModeArgumentFormat, &a, &b);
    e = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (e != 0) {
        UnitActorManager_SetDoubleAnimationStepEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, e, 0);
        UnitActorManager_SetAlternateFrameAnimationStepEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, e, 0);
        switch (b) {
        case 1: UnitActorManager_SetDoubleAnimationStepEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, e, 1); break;
        case 2: UnitActorManager_SetAlternateFrameAnimationStepEnabled(Battle_GetContext() + 0x1b8 + 0x9c00, e, 1); break;
        }
    }
    return 2;
}
