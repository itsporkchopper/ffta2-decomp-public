#include "types.h"

extern void UnitActor_QueueBattleTaskPause(void *o, u32 a, u32 b);
extern u32 UnitActor_IsAnimationLooping(u32 a);
extern u32 UnitActor_IsAnimationPaused(u32 a);
extern u32 UnitActor_GetAnimationId(u32 a);
extern u32 UnitActor_GetDirection(u32 a);
extern void UnitActor_QueueAnimation(void *o, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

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
