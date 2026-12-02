#include "types.h"
#include "unit_actor.h"
extern void UnitActor_UpdateInstanceTileVertexColorMode(void);
void UnitActor_SetTileVertexColorUpdatesEnabled(UnitActor *actor, s32 enabled)
{
    if (enabled != 0) {
        actor->positionCallback = (void *)UnitActor_UpdateInstanceTileVertexColorMode;
        actor->positionCallbackArg = actor;
    } else {
        actor->positionCallback = 0;
        actor->instanceFlags &= ~0x2000000;
    }
    actor->unk_36 = -1;
    actor->unk_38 = -1;
    actor->unk_3a = -1;
}
