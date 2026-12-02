#include "types.h"
#include "unit_actor.h"

void UnitActor_SetAlpha(UnitActor *actor, u32 alpha)
{
    if (!(actor->unk_f4 & 4)) {
        actor->alpha = alpha;
    }
}
