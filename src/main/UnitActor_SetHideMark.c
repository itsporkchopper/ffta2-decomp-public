#include "types.h"
#include "unit_actor.h"
void UnitActor_SetHideMark(UnitActor *unitActor, s32 hideMarked)
{
    if (hideMarked) unitActor->flags |= 0x4000; else unitActor->flags &= ~0x4000;
}
