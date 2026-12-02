#include "types.h"

extern void UnitActor_QueueBattleTaskPause(void *manager, u32 actor, u32 pause);
extern u32 UnitActor_IsAnimationLooping(u32 actor);
extern u32 UnitActor_IsAnimationPaused(u32 actor);
extern u32 UnitActor_GetAnimationId(u32 actor);
extern u32 UnitActor_GetDirection(u32 actor);
extern void UnitActor_QueueAnimation(void *manager, u32 actor, u32 animationId, u32 facing, u32 flags, u32 forceCacheCleanup, u32 prepend);

void UnitActor_QueueCurrentAnimation(void *manager, u32 actor)
{
    u32 loopFlag, pauseFlag, animationId;
    UnitActor_QueueBattleTaskPause(manager, actor, 1);
    if (UnitActor_IsAnimationLooping(actor) != 0) {
        loopFlag = 4;
    } else {
        loopFlag = 0;
    }
    if (UnitActor_IsAnimationPaused(actor) != 0) {
        pauseFlag = 2;
    } else {
        pauseFlag = 0;
    }
    animationId = UnitActor_GetAnimationId(actor);
    UnitActor_QueueAnimation(manager, actor, animationId, UnitActor_GetDirection(actor), (u8)(pauseFlag | loopFlag), 0, 0);
    UnitActor_QueueBattleTaskPause(manager, actor, 0);
}
