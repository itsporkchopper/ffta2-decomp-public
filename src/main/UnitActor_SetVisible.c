#include "types.h"
#include "unit_actor.h"
void UnitActor_SetVisible(UnitActor *actor, s32 visible)
{
    if (visible) actor->instanceFlags |= 1; else actor->instanceFlags &= ~1;
}
