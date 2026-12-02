#include "unit_actor.h"

void UnitActor_BeginMovementPath(UnitActor *unitActor, u16 v, u32 movementCommands, s32 c)
{
    unitActor->unk_82 = v;
    unitActor->unk_80 = 0;
    unitActor->unk_84 = 0;
    unitActor->movementPath = (u8 *)movementCommands;
    unitActor->unk_86_0 = 0;
    unitActor->movementPending = 1;
    unitActor->unk_86_1 = 0;
    if (c != 0) unitActor->unk_86_1 = 1;
}
