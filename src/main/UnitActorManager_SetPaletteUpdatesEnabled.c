#include "types.h"

extern void UnitActor_SetPaletteUpdatesEnabled(void *n, u32 x);

typedef struct ActorListNodeAccess {
    struct ActorListNodeAccess *next;
} ActorListNodeAccess;

void UnitActorManager_SetPaletteUpdatesEnabled(u8 *manager, u32 enabled)
{
    ActorListNodeAccess *actor = *(ActorListNodeAccess **)(manager + 0x25a0);
    goto cond;
body:
    UnitActor_SetPaletteUpdatesEnabled(actor, enabled);
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
