#include "battle_context.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSetUnitActorAnimationStepModeArgumentFormat[];
extern BattleContext *Battle_GetContext(void);
extern s32 UnitActor_FindByUnit(u8 *, s32);
extern void UnitActorManager_SetDoubleAnimationStepEnabled(u8 *, s32, s32);
extern void UnitActorManager_SetAlternateFrameAnimationStepEnabled(u8 *, s32, s32);
s32 BattleScriptNative_SetUnitActorAnimationStepMode(void *vmContext, u32 functionId)
{
    s32 unitKey, stepMode;
    s32 actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptNativeSetUnitActorAnimationStepModeArgumentFormat, &unitKey, &stepMode);
    actor = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unitKey);
    if (actor != 0) {
        UnitActorManager_SetDoubleAnimationStepEnabled((u8 *)&Battle_GetContext()->actorManager, actor, 0);
        UnitActorManager_SetAlternateFrameAnimationStepEnabled((u8 *)&Battle_GetContext()->actorManager, actor, 0);
        switch (stepMode) {
        case 1: UnitActorManager_SetDoubleAnimationStepEnabled((u8 *)&Battle_GetContext()->actorManager, actor, 1); break;
        case 2: UnitActorManager_SetAlternateFrameAnimationStepEnabled((u8 *)&Battle_GetContext()->actorManager, actor, 1); break;
        }
    }
    return 2;
}
