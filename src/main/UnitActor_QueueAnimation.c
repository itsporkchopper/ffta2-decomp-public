#include "unit_actor.h"
extern UnitActorCommand *UnitActor_PrependCommand(void *manager, void *n);
extern UnitActorCommand *UnitActor_EnqueueCommand(void *actorManager, void *n);
extern void UnitActor_QueueAnimationCacheCleanup(void *manager, void *insertCommand, void *n, u32 animationId, u32 facing);
extern void UnitActor_QueueAnimationCommand(void *manager, void *insertCommand, void *n, u32 animationId, u32 facing, u32 flags);
typedef struct { u8 p[0x2000]; u8 q[0x5a8]; void *projectionActor; } UnitActorManagerQueueView;

void UnitActor_QueueAnimation(UnitActorManagerQueueView *actorManager, void *actor, u32 animationId, u32 facing, u32 flags, u32 forceCacheCleanup, u32 prepend)
{
    switch (animationId < 0xff) { case 0: return; }
    if (prepend != 0) {
        if (forceCacheCleanup == 0 && actorManager->projectionActor != actor) goto skip;
        UnitActor_QueueAnimationCacheCleanup(actorManager, UnitActor_PrependCommand, actor, animationId, facing);
skip:
        UnitActor_QueueAnimationCommand(actorManager, UnitActor_PrependCommand, actor, animationId, facing, flags);
        return;
    }
    UnitActor_QueueAnimationCommand(actorManager, UnitActor_EnqueueCommand, actor, animationId, facing, flags);
    if (forceCacheCleanup == 0 && actorManager->projectionActor != actor) return;
    UnitActor_QueueAnimationCacheCleanup(actorManager, UnitActor_EnqueueCommand, actor, animationId, facing);
}
