#include "types.h"
#include "unit_actor.h"

extern void UnitActor_SetPaletteUpdatesEnabled(void *n, u32 x);

void UnitActorManager_SetPaletteUpdatesEnabled(UnitActorManager *manager, u32 enabled)
{
    UnitActor *actor = manager->activeActorHead;
    goto cond;
body:
    UnitActor_SetPaletteUpdatesEnabled(actor, enabled);
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
