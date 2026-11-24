#include "types.h"
extern void *UnitActor_PrependCommand(void *a, void *n);
extern void *UnitActor_EnqueueCommand(void *a, void *n);
extern void UnitActor_QueueAnimationCacheCleanup(void *a, void *fn, void *n, u32 c, u32 d);
extern void UnitActor_QueueAnimationCommand(void *a, void *fn, void *n, u32 c, u32 d, u32 e);
typedef struct { u8 p[0x2000]; u8 q[0x5a8]; void *groupActor; } A;

void UnitActor_QueueAnimation(A *manager, void *actor, u32 animationId, u32 facing, u32 flags, u32 f, u32 prepend)
{
    switch (animationId < 0xff) { case 0: return; }
    if (prepend != 0) {
        if (f == 0 && manager->groupActor != actor) goto skip;
        UnitActor_QueueAnimationCacheCleanup(manager, UnitActor_PrependCommand, actor, animationId, facing);
skip:
        UnitActor_QueueAnimationCommand(manager, UnitActor_PrependCommand, actor, animationId, facing, flags);
        return;
    }
    UnitActor_QueueAnimationCommand(manager, UnitActor_EnqueueCommand, actor, animationId, facing, flags);
    if (f == 0 && manager->groupActor != actor) return;
    UnitActor_QueueAnimationCacheCleanup(manager, UnitActor_EnqueueCommand, actor, animationId, facing);
}
