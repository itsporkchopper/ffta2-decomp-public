#include "types.h"
extern u32 UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern void UnitActor_QueueStateAnimation(u32, u32, u32);
void UnitActor_QueueStateAnimationByUnit(u32 actorManager, u32 unit, u32 pauseAtFirstFrame)
{
    u32 actor = UnitActor_FindByUnit((u8 *)actorManager, unit);
    if (actor == 0) return;
    UnitActor_QueueStateAnimation(actorManager, actor, pauseAtFirstFrame);
}
