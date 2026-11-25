#include "types.h"

extern void UnitActor_RefreshPaletteEffectMode(void *n);
extern void UnitActor_RebuildPaletteBuffer(void *self, void *n);

typedef struct ActorListNodeAccess { struct ActorListNodeAccess *next; } ActorListNodeAccess;

void UnitActorManager_RebuildPaletteEffects(u8 *self)
{
    ActorListNodeAccess *actor;
    actor = *(ActorListNodeAccess **)(self + 0x25a0);
    goto cond;
body:
    UnitActor_RefreshPaletteEffectMode(actor);
    UnitActor_RebuildPaletteBuffer(self, actor);
    actor = actor->next;
cond:
    if (actor != 0) goto body;
}
