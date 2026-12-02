#ifndef FFTA2_EVENT_PATH_H
#define FFTA2_EVENT_PATH_H

#include "unit_actor_movement.h"

/* Authored paths become movement commands in the same storage. */
typedef UnitActorMovementCommand EventPathPoint;

typedef struct {
    u8 firstPathIndex;
    u8 secondPathIndex;
} EventPathEndpointIndices;

EventPathPoint *EventPath_GetBuffer(s32 pathIndex);
s32 EventPath_GetNodeCount(EventPathPoint *points);
u32 EventPath_CopyPoints(EventPathPoint *destination, u32 pathIndex, s32 reverseOrder);
s32 EventPath_FindSharedEndpoint(EventPathEndpointIndices *endpointIndices, EventPathPoint *firstPath, EventPathPoint *secondPath);
s32 EventScript_QueueUnitMoveFromPath(EventPathPoint (*pathStorage)[16], s32 unitSelector, s32 pathIndex, s32 movementMode,
                                    s32 movementFlags, s32 reverseOrder, s32 removeFlaggedTilePoints);

#endif
