#include "types.h"
#include "sprite_resource.h"
#include "unit_actor.h"

u16 UnitActor_GetAnimationId(UnitActor *actor)
{
    if (actor->animationEntry == 0) return 0;
    return actor->animationEntry->animation->animationId;
}
