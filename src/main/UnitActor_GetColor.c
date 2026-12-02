#include "types.h"
#include "unit_actor.h"

u16 UnitActor_GetColor(UnitActor *actor)
{
    if (actor->unk_f4 & 8) {
        return 0x7fff;
    }
    return actor->color;
}
