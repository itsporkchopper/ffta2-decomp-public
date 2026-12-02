#include "types.h"
#include "unit_actor.h"
void UnitActor_GetWorldPosition(UnitActor *actor, s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut)
{
    *worldXOut = actor->worldX;
    *worldHeightOut = actor->worldHeight;
    *worldZOut = actor->worldZ;
}
