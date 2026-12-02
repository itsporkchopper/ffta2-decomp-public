#ifndef FFTA2_UNIT_ACTOR_MOVEMENT_H
#define FFTA2_UNIT_ACTOR_MOVEMENT_H

#include "assert_size.h"
#include "types.h"

typedef struct UnitActorMovementCommand {
    u8 direction;
    u8 opcode;
    u8 destinationTileX;
    u8 destinationTileY;
} UnitActorMovementCommand;
SYSTEM_DATA_ASSERT_SIZE(UnitActorMovementCommand, 4);

s32 Battle_BuildTileSearchPath(void *tileSearchRequest,
    UnitActorMovementCommand *movementCommands, s32 destinationTileX, s32 destinationTileY);

#endif
