#include "types.h"
#include "unit_actor.h"

void UnitActor_SetAlphaLocked(UnitActor *actor, u32 locked)
{
    actor->unk_f4 &= ~4;
    if (locked != 0) {
        actor->unk_f4 |= 4;
    }
}
