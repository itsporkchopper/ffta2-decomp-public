#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptGetUnitActorAnimationAndDirectionArgumentFormat[];
extern s32 UnitActor_GetAnimationId(void);
extern s32 UnitActor_GetDirection(void *);
s32 BattleScriptNative_GetUnitActorAnimationAndDirection(void *vm, u32 functionId)
{
    s32 unitKey;
    s32 *animationIdOut, *directionOut;
    void *actor;
    ScriptVm_ReadArguments(vm, gBattleScriptGetUnitActorAnimationAndDirectionArgumentFormat, &unitKey, &animationIdOut, &directionOut);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey);
    *animationIdOut = UnitActor_GetAnimationId();
    *directionOut = UnitActor_GetDirection(actor);
    return 2;
}
