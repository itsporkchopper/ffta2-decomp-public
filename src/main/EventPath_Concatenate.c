#include "event_path.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern void MI_CpuCopy8();
extern void MI_CpuFill8();
extern void EventPath_MarkBuildActivity();
typedef struct { EventPathEndpointIndices endpoints; EventPathPoint secondPathCopy[16]; EventPathPoint firstPathCopy[16]; } EventPathJoinWorkspaceView;
void EventPath_Concatenate(u32 destinationIndex, u32 firstSourceIndex, u32 secondSourceIndex)
{
    EventPathJoinWorkspaceView joinData;
    EventPathPoint *firstPath;
    EventPathPoint *secondPath;
    EventPathPoint *destination;
    EventPathPoint *firstCopy;
    EventPathPoint *secondCopy;
    EventPathPoint *firstOutPoint;
    EventPathPoint *firstInPoint;
    EventPathPoint *secondInPoint;
    EventPathPoint *secondOutPoint;
    EventPathPoint *lastPoint;
    EventPathPoint *terminalPoint;
    s32 pointCount;
    s32 firstCount;
    s32 secondCount;
    s32 sourcePointIndex;
    firstPath = EventPath_GetBuffer(firstSourceIndex);
    secondPath = EventPath_GetBuffer(secondSourceIndex);
    EventPath_FindSharedEndpoint(&joinData.endpoints, firstPath, secondPath);
    MI_CpuCopy8(firstPath, joinData.firstPathCopy, 0x40);
    MI_CpuCopy8(secondPath, joinData.secondPathCopy, 0x40);
    destination = EventPath_GetBuffer(destinationIndex);
    MI_CpuFill8(destination, 0, 0x40);
    firstCount = EventPath_GetNodeCount(joinData.firstPathCopy);
    secondCount = EventPath_GetNodeCount(joinData.secondPathCopy);
    pointCount = 0;
    if (joinData.endpoints.firstPathIndex == 0) {
        sourcePointIndex = firstCount - 1;
        goto c1;
    b1:
        firstCopy = joinData.firstPathCopy;
        firstInPoint = &firstCopy[sourcePointIndex];
        firstOutPoint = &destination[pointCount];
        pointCount++;
        firstOutPoint->destinationTileX = firstInPoint->destinationTileX;
        firstOutPoint->destinationTileY = firstInPoint->destinationTileY;
        sourcePointIndex--;
    c1:
        if (sourcePointIndex >= 0) goto b1;
    } else {
        MI_CpuCopy8(joinData.firstPathCopy, &destination[pointCount], firstCount * 4);
        pointCount += firstCount;
    }
    if (joinData.endpoints.secondPathIndex == 0) {
        MI_CpuCopy8(&joinData.secondPathCopy[1], &destination[pointCount], secondCount * 4 - 1);
        pointCount += secondCount - 1;
    } else {
        sourcePointIndex = secondCount - 2;
        goto c2;
    b2:
        secondCopy = joinData.secondPathCopy;
        secondInPoint = &secondCopy[sourcePointIndex];
        secondOutPoint = &destination[pointCount];
        pointCount++;
        secondOutPoint->destinationTileX = secondInPoint->destinationTileX;
        secondOutPoint->destinationTileY = secondInPoint->destinationTileY;
        sourcePointIndex--;
    c2:
        if (sourcePointIndex >= 0) goto b2;
    }
    lastPoint = &destination[pointCount - 1];
    terminalPoint = &destination[pointCount];
    terminalPoint->destinationTileX = lastPoint->destinationTileX;
    terminalPoint->destinationTileY = lastPoint->destinationTileY;
    terminalPoint->opcode = 0xff;
    EventPath_MarkBuildActivity(destinationIndex);
}
