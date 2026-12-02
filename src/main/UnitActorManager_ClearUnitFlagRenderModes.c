#include "types.h"
#include "unit_actor.h"
void UnitActorManager_ClearUnitFlagRenderModes(UnitActorManager *p)
{
    UnitActor *n = p->activeActorHead;
    goto cond;
body:
    n->flags &= ~0x1800;
    n = n->next;
cond:
    if (n != 0) goto body;
}
