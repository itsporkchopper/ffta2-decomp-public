#include "types.h"
#include "unit_actor.h"
#pragma opt_common_subs off
#pragma opt_lifetimes off
#pragma opt_loop_invariants off
#pragma opt_propagation off


typedef struct UnitActorAvoidanceCommand { u8 direction, opcode, destinationTileX, destinationTileY; } UnitActorAvoidanceCommand;

extern void UnitActor_GetTilePosition(UnitActor *actor, u8 *tileXOut, u8 *tileYOut);
extern void UnitActor_CalculateAvoidanceOffsetDirection(s32 currentDirection, s32 nextDirection, s32 previousTileX, s32 previousTileY, s8 *directionXOut, s8 *directionZOut);
extern s32 abs(s32 value);

s32 UnitActorManager_UpdateMovementAvoidanceOffsets(UnitActorManager *actorManager, UnitActor *movingActor, s32 avoidanceResult, UnitActor *otherActor)
{
    UnitActorAvoidanceCommand *currentCommand;
    s32 v;
    UnitActorAvoidanceCommand *previousCommand;
    u8 otherActorTileYX[2];
    UnitActorAvoidanceCommand *nextCommand;
    s32 avoidanceOffsetMagnitude;
    s32 absoluteWorldXDistance;

    avoidanceResult = 1;
    currentCommand = &((UnitActorAvoidanceCommand *)movingActor->movementPath)[movingActor->unk_80];
    if (currentCommand->opcode != 0xff) nextCommand = &((UnitActorAvoidanceCommand *)movingActor->movementPath)[movingActor->unk_80 + 1];
    else nextCommand = currentCommand;
    previousCommand = movingActor->unk_80 != 0 ? &((UnitActorAvoidanceCommand *)movingActor->movementPath)[movingActor->unk_80 - 1] : currentCommand;

    if (currentCommand->opcode != 0x30 && currentCommand->opcode != 0x31 && currentCommand->opcode != 0x32 &&
        currentCommand->opcode != 0x10 && currentCommand->opcode != 0x11 && currentCommand->opcode != 0x12) goto go;
    return 1;
go:
    otherActor = actorManager->activeActorHead;
    goto cond;
body:
    {
        if (otherActor == movingActor || otherActor->animationEntry == 0) goto next;
        UnitActor_GetTilePosition(otherActor, &otherActorTileYX[1], &otherActorTileYX[0]);
        if (currentCommand->destinationTileX == otherActorTileYX[1] && currentCommand->destinationTileY == otherActorTileYX[0]) {
            if (!(otherActor->flags & 0x20)) {
                UnitActor_CalculateAvoidanceOffsetDirection(currentCommand->direction, nextCommand->direction, previousCommand->destinationTileX, previousCommand->destinationTileY, &otherActor->unk_dc, &otherActor->unk_dd);
                otherActor->flags |= 0x20;
                otherActor->unk_de = otherActor->worldX;
                otherActor->unk_e0 = otherActor->worldZ;
            }
            absoluteWorldXDistance = abs(currentCommand->destinationTileX * 32 + 16 - movingActor->worldX);
            v = absoluteWorldXDistance + abs(currentCommand->destinationTileY * 32 + 16 - movingActor->worldZ);
            v = 0x1e - v;
            if (v < 0) v = 0;
            if (v > 0x1e) v = 0x1e;
            avoidanceOffsetMagnitude = v >> 1;
            avoidanceResult = 0;
            otherActor->worldX = otherActor->unk_de + otherActor->unk_dc * avoidanceOffsetMagnitude;
            otherActor->worldZ = otherActor->unk_e0 + otherActor->unk_dd * avoidanceOffsetMagnitude;
        } else if (otherActor->flags & 0x20) {
            avoidanceResult = 0;
            absoluteWorldXDistance = abs(otherActorTileYX[1] * 32 + 16 - movingActor->worldX);
            v = absoluteWorldXDistance + abs(otherActorTileYX[0] * 32 + 16 - movingActor->worldZ);
            v = 0x1e - v;
            if (v < 0) v = 0;
            if (v > 0x1e) v = 0x1e;
            avoidanceOffsetMagnitude = v >> 1;
            otherActor->worldX = otherActor->unk_de + otherActor->unk_dc * avoidanceOffsetMagnitude;
            otherActor->worldZ = otherActor->unk_e0 + otherActor->unk_dd * avoidanceOffsetMagnitude;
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
