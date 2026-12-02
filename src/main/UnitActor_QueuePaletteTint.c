#include "types.h"
#include "unit_actor.h"
extern UnitActorCommand *UnitActor_EnqueueCommand(u32, u32);
extern s32 _s32_div_f(s32, s32);
void UnitActor_QueuePaletteTint(u32 manager, u32 actor, s32 stepCount, s32 tintStrength, u16 tintColor)
{
    UnitActorCommand *command = UnitActor_EnqueueCommand(manager, actor);
    command->flags = UNIT_ACTOR_COMMAND_FLAG_IN_USE;
    command->kind = UNIT_ACTOR_COMMAND_KIND_PALETTE_TINT;
    command->tint.strength = tintStrength << 12;
    command->tint.color = tintColor;
    if (stepCount < 0) {
        command->tint.step = 0;
        return;
    }
    command->tint.step = _s32_div_f(command->tint.strength, stepCount);
    if (command->tint.step <= 0) command->tint.step = 1;
}
