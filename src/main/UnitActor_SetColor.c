#include "types.h"
#include "unit_actor.h"

void UnitActor_SetColor(UnitActor *actor, u32 color)
{
    if (!(actor->unk_f4 & 8)) {
        actor->color = color;
    }
}
