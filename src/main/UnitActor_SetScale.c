#include "types.h"
#include "unit_actor.h"

extern void *UnitActor_GetUnit(void *actor);
extern u32 Unit_UsesThreeByTwoFootprint(void *unit);

void UnitActor_SetScale(UnitActor *actor, u32 scale0, u32 scale1)
{
    void *unit = UnitActor_GetUnit(actor);
    if (actor->unk_f4 & 0x10) return;
    if (Unit_UsesThreeByTwoFootprint(unit) == 0) {
        actor->scale0 = scale0;
        actor->scale1 = scale1;
    }
}
