#include "types.h"
#include "unit_actor.h"

void UnitActor_SetPivot(UnitActor *actor, u32 pivot0, u32 pivot1)
{
    if (!(actor->unk_f4 & 0x20)) {
        actor->pivot0 = pivot0;
        actor->pivot1 = pivot1;
    }
}
