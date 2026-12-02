#include "types.h"
#include "unit_actor.h"
extern void UnitActor_SetTileVertexColorUpdatesEnabled(void *n, s32 enabled);
void UnitActorManager_SetTileVertexColorUpdatesEnabled(UnitActorManager *actorManager, s32 enabled)
{
    UnitActor *n = actorManager->activeActorHead;
    goto cond;
body:
    UnitActor_SetTileVertexColorUpdatesEnabled(n, enabled);
    n = n->next;
cond:
    if (n != 0) goto body;
}
