#include "types.h"
#include "unit_actor.h"

u16 UnitActor_NextRandomU16(UnitActor *actor)
{
    u32 nextState = actor->randomIncrement + actor->randomMultiplier * actor->randomState;
    actor->randomState = nextState;
    return nextState >> 16;
}
