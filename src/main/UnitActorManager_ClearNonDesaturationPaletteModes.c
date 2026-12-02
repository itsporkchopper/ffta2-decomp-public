#include "types.h"
#include "unit_actor.h"
void UnitActorManager_ClearNonDesaturationPaletteModes(UnitActorManager *actorManager)
{
    UnitActor *n = actorManager->activeActorHead;
    goto cond;
body:
    if (n->paletteEffectMode != 1) n->paletteEffectMode = 0;
    n = n->next;
cond:
    if (n != 0) goto body;
}
