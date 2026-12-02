#include "types.h"
#include "unit_actor.h"

extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_UsesThreeByThreeFootprint(void *unit);
extern u32 Unit_UsesThreeByTwoFootprint(void *unit);

void UnitActor_SetRotation(UnitActor *actor, u32 rotation)
{
    void *unit = UnitActor_GetUnit(actor);
    if (Unit_UsesThreeByThreeFootprint(unit) != 0) return;
    if (Unit_UsesThreeByTwoFootprint(unit) == 0) {
        actor->rotation = rotation;
    }
}
