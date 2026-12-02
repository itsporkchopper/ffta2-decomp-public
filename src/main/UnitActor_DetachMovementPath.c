#include "unit_actor.h"

u32 UnitActor_DetachMovementPath(UnitActor *unitActor)
{
    u32 movementCommands = (u32)unitActor->movementPath;
    unitActor->unk_86_0 = 0;
    unitActor->movementPending = 0;
    unitActor->unk_86_1 = 0;
    unitActor->movementPath = 0;
    return movementCommands;
}
