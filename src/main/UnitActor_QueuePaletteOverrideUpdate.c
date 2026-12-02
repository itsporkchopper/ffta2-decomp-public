#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_EnqueueCommand(u32, u32);
void UnitActor_QueuePaletteOverrideUpdate(u32 manager, u32 actor)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->kind = UNIT_ACTOR_COMMAND_KIND_PALETTE_OVERRIDE_UPDATE;
}
