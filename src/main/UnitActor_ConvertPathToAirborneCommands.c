#include "unit_actor_movement.h"
void UnitActor_ConvertPathToAirborneCommands(void *unused, u8 *movementCommands)
{
    UnitActorMovementCommand *command;
    s32 i;
    movementCommands[1] = 0x10;
    command = (UnitActorMovementCommand *)(movementCommands + 4);
    i = 0;
    goto cond;
body:
    command->opcode = 0x11;
    command++;
    i++;
cond:
    if (command->opcode != 0xff) goto body;
    if (i > 1) {
        command[-1].opcode = 0x12;
        return;
    }
    command[1] = command[0];
    command->opcode = 0x12;
    command[1].opcode = 0xff;
}
