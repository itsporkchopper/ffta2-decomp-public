#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptQueueUnitActorAnimationArgumentFormat[];
extern void UnitActor_QueueAnimationByUnit(u32 unit, u32 animationId, u32 facing, u32 flags, u32 forceCacheCleanup);
s32 BattleScriptNative_QueueUnitActorAnimation(void *vm, u32 functionId)
{
    s32 unitKey, animationId, directionCode, d, e;
    ScriptVm_ReadArguments(vm, gBattleScriptQueueUnitActorAnimationArgumentFormat, &unitKey, &animationId, &directionCode, &d, &e);
    UnitActor_QueueAnimationByUnit(unitKey, (u16)animationId, directionCode & 0xff, ((d ? 2 : 0) | (e ? 4 : 0)) & 0xff, 0);
    return 2;
}
