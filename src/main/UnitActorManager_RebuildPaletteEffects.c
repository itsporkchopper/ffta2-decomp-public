#include "types.h"
#include "unit_actor.h"

extern void UnitActor_RefreshPaletteEffectMode(void *n);
extern void UnitActor_RebuildPaletteBuffer(void *self, void *n);

void UnitActorManager_RebuildPaletteEffects(UnitActorManager *self)
{
    UnitActor *actor;
    actor = self->activeActorHead;
    goto cond;
body:
    UnitActor_RefreshPaletteEffectMode(actor);
    UnitActor_RebuildPaletteBuffer(self, actor);
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
