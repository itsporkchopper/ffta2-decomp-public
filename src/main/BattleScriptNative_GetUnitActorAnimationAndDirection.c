#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptGetUnitActorAnimationAndDirectionArgumentFormat[];
extern s32 UnitActor_GetAnimationId(UnitActor *actor);
extern s32 UnitActor_GetDirection(void *);
s32 BattleScriptNative_GetUnitActorAnimationAndDirection(void *vmContext, u32 functionId)
{
    s32 unitKey;
    s32 *animationIdOut, *directionOut;
    void *actor;
    ScriptVm_ReadArguments(vmContext, gBattleScriptGetUnitActorAnimationAndDirectionArgumentFormat, &unitKey, &animationIdOut, &directionOut);
    actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unitKey);
    *animationIdOut = UnitActor_GetAnimationId(actor);
    *directionOut = UnitActor_GetDirection(actor);
    return 2;
}
