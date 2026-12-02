#include "types.h"
#include "unit_actor.h"

extern u32 UnitActor_CollectFirstLayerAnimationEvents(s16 *, UnitActor *);

u32 UnitActor_HasFirstLayerEvent9(UnitActor *actor)
{
    s16 eventValues[16];
    s32 i;
    s32 eventCount = UnitActor_CollectFirstLayerAnimationEvents(eventValues, actor);
    i = 0;
    goto cond;
body:
    if (eventValues[i] == 9) return 1;
    i++;
cond:
    if (i < eventCount) goto body;
    return 0;
}
