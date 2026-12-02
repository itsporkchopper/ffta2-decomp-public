#include "types.h"

extern void UnitActor_PreloadAnimation(void *, void *, s32, s32);

void UnitActor_PreloadAnimationsForPairedFade(void *actorManager, void *actor)
{
    UnitActor_PreloadAnimation(actorManager, actor, 3, 0);
    UnitActor_PreloadAnimation(actorManager, actor, 2, 0);
}
