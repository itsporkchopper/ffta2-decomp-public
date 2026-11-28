#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptQueueUnitActorAnimationArgumentFormat[];
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
s32 BattleScriptNative_QueueUnitActorAnimation(void *vm, u32 functionId)
{
    s32 unitKey, animationId, directionCode, d, e;
    ScriptVm_ReadArguments(vm, gBattleScriptQueueUnitActorAnimationArgumentFormat, &unitKey, &animationId, &directionCode, &d, &e);
    UnitActor_QueueAnimationByUnit(unitKey, (u16)animationId, directionCode & 0xff, ((d ? 2 : 0) | (e ? 4 : 0)) & 0xff, 0);
    return 2;
}
