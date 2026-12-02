#include "types.h"
#include "unit_actor.h"

extern UnitActorCommand *UnitActor_EnqueueCommand(void *, void *);

void UnitActor_QueuePaletteUpdatesEnabled(void *manager, void *actor, u8 enabled)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    command->kind = UNIT_ACTOR_COMMAND_KIND_PALETTE_UPDATES_ENABLED;
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->paletteUpdates.enabled = enabled;
}
