#include "types.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off


typedef struct UnitActorAvoidanceCommand { u8 direction, opcode, destinationTileX, destinationTileY; } UnitActorAvoidanceCommand;

typedef struct UnitActorAvoidanceStateView {
    struct UnitActorAvoidanceStateView *next;
    u8 p4[0x2c];
    s16 worldX;
    u8 p32[2];
    s16 worldZ;
    u8 p36[0x3e];
    void *animationEntry;
    u8 p78[0x62];
    u16 flags;
    s8 avoidanceDirectionX;
    s8 avoidanceDirectionZ;
    s16 avoidanceOriginWorldX;
    s16 avoidanceOriginWorldZ;
} UnitActorAvoidanceStateView;

typedef struct UnitActorAvoidanceMovingActorView {
    u8 p0[0x30];
    s16 worldX;
    u8 p32[2];
    s16 worldZ;
    u8 p36[0x4a];
    u16 movementCommandIndex;
    u8 p82[6];
    UnitActorAvoidanceCommand *movementCommands;
} UnitActorAvoidanceMovingActorView;

extern void UnitActor_GetTilePosition(UnitActorAvoidanceStateView *actor, u8 *tileXOut, u8 *tileYOut);
extern void UnitActor_CalculateAvoidanceOffsetDirection(s32 currentDirection, s32 nextDirection, s32 previousTileX, s32 previousTileY, s8 *directionXOut, s8 *directionZOut);
extern s32 abs(s32 value);

s32 UnitActorManager_UpdateMovementAvoidanceOffsets(u8 *actorManager, UnitActorAvoidanceMovingActorView *movingActor, s32 avoidanceResult, UnitActorAvoidanceStateView *otherActor)
{
    UnitActorAvoidanceCommand *currentCommand;
    s32 v;
    UnitActorAvoidanceCommand *previousCommand;
    u8 otherActorTileYX[2];
    UnitActorAvoidanceCommand *nextCommand;
    s32 avoidanceOffsetMagnitude;
    s32 absoluteWorldXDistance;

    avoidanceResult = 1;
    currentCommand = &movingActor->movementCommands[movingActor->movementCommandIndex];
    if (currentCommand->opcode != 0xff) nextCommand = &movingActor->movementCommands[movingActor->movementCommandIndex + 1];
    else nextCommand = currentCommand;
    previousCommand = movingActor->movementCommandIndex != 0 ? &movingActor->movementCommands[movingActor->movementCommandIndex - 1] : currentCommand;

    if (currentCommand->opcode != 0x30 && currentCommand->opcode != 0x31 && currentCommand->opcode != 0x32 &&
        currentCommand->opcode != 0x10 && currentCommand->opcode != 0x11 && currentCommand->opcode != 0x12) goto go;
    return 1;
go:
    otherActor = *(UnitActorAvoidanceStateView **)(actorManager + 0x25a0);
    goto cond;
body:
    {
        if (otherActor == (UnitActorAvoidanceStateView *)movingActor || otherActor->animationEntry == 0) goto next;
        UnitActor_GetTilePosition(otherActor, &otherActorTileYX[1], &otherActorTileYX[0]);
        if (currentCommand->destinationTileX == otherActorTileYX[1] && currentCommand->destinationTileY == otherActorTileYX[0]) {
            if (!(otherActor->flags & 0x20)) {
                UnitActor_CalculateAvoidanceOffsetDirection(currentCommand->direction, nextCommand->direction, previousCommand->destinationTileX, previousCommand->destinationTileY, &otherActor->avoidanceDirectionX, &otherActor->avoidanceDirectionZ);
                otherActor->flags |= 0x20;
                otherActor->avoidanceOriginWorldX = otherActor->worldX;
                otherActor->avoidanceOriginWorldZ = otherActor->worldZ;
            }
            absoluteWorldXDistance = abs(currentCommand->destinationTileX * 32 + 16 - movingActor->worldX);
            v = absoluteWorldXDistance + abs(currentCommand->destinationTileY * 32 + 16 - movingActor->worldZ);
            v = 0x1e - v;
            if (v < 0) v = 0;
            if (v > 0x1e) v = 0x1e;
            avoidanceOffsetMagnitude = v >> 1;
            avoidanceResult = 0;
            otherActor->worldX = otherActor->avoidanceOriginWorldX + otherActor->avoidanceDirectionX * avoidanceOffsetMagnitude;
            otherActor->worldZ = otherActor->avoidanceOriginWorldZ + otherActor->avoidanceDirectionZ * avoidanceOffsetMagnitude;
        } else if (otherActor->flags & 0x20) {
            avoidanceResult = 0;
            absoluteWorldXDistance = abs(otherActorTileYX[1] * 32 + 16 - movingActor->worldX);
            v = absoluteWorldXDistance + abs(otherActorTileYX[0] * 32 + 16 - movingActor->worldZ);
            v = 0x1e - v;
            if (v < 0) v = 0;
            if (v > 0x1e) v = 0x1e;
            avoidanceOffsetMagnitude = v >> 1;
            otherActor->worldX = otherActor->avoidanceOriginWorldX + otherActor->avoidanceDirectionX * avoidanceOffsetMagnitude;
            otherActor->worldZ = otherActor->avoidanceOriginWorldZ + otherActor->avoidanceDirectionZ * avoidanceOffsetMagnitude;
            if (avoidanceOffsetMagnitude == 0) {
                otherActor->flags &= ~0x20;
                avoidanceResult = 1;
            }
        }
    }
next:
    otherActor = otherActor->next;
cond:
    if (otherActor != 0) goto body;
    return avoidanceResult;
}
