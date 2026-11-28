#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern u8 *EventPath_GetBuffer();
extern void EventPath_FindSharedEndpoint();
extern void MI_CpuCopy8();
extern void MI_CpuFill8();
extern s32 EventPath_GetNodeCount();
extern void EventPath_MarkBuildActivity();
typedef struct { u8 a, endMarker, tileX, tileY; } EventPathPointRecordView;
typedef struct { u8 firstEndpointIndex, secondEndpointIndex; EventPathPointRecordView secondPathCopy[16]; EventPathPointRecordView firstPathCopy[16]; } EventPathJoinWorkspaceView;
void EventPath_Concatenate(u32 destinationIndex, u32 firstSourceIndex, u32 secondSourceIndex)
{
    EventPathJoinWorkspaceView joinData;
    EventPathPointRecordView *firstPath;
    EventPathPointRecordView *secondPath;
    EventPathPointRecordView *destination;
    EventPathPointRecordView *firstCopy;
    EventPathPointRecordView *secondCopy;
    EventPathPointRecordView *firstOutPoint;
    EventPathPointRecordView *firstInPoint;
    EventPathPointRecordView *secondInPoint;
    EventPathPointRecordView *secondOutPoint;
    EventPathPointRecordView *lastPoint;
    EventPathPointRecordView *terminalPoint;
    s32 pointCount;
    s32 firstCount;
    s32 secondCount;
    s32 sourcePointIndex;
    firstPath = (EventPathPointRecordView *)EventPath_GetBuffer(firstSourceIndex);
    secondPath = (EventPathPointRecordView *)EventPath_GetBuffer(secondSourceIndex);
    EventPath_FindSharedEndpoint(&joinData, firstPath, secondPath);
    MI_CpuCopy8(firstPath, joinData.firstPathCopy, 0x40);
    MI_CpuCopy8(secondPath, joinData.secondPathCopy, 0x40);
    destination = (EventPathPointRecordView *)EventPath_GetBuffer(destinationIndex);
    MI_CpuFill8(destination, 0, 0x40);
    firstCount = EventPath_GetNodeCount(joinData.firstPathCopy);
    secondCount = EventPath_GetNodeCount(joinData.secondPathCopy);
    pointCount = 0;
    if (joinData.firstEndpointIndex == 0) {
        sourcePointIndex = firstCount - 1;
        goto c1;
    b1:
        firstCopy = joinData.firstPathCopy;
        firstInPoint = &firstCopy[sourcePointIndex];
        firstOutPoint = &destination[pointCount];
        pointCount++;
        firstOutPoint->tileX = firstInPoint->tileX;
        firstOutPoint->tileY = firstInPoint->tileY;
        sourcePointIndex--;
    c1:
        if (sourcePointIndex >= 0) goto b1;
    } else {
        MI_CpuCopy8(joinData.firstPathCopy, &destination[pointCount], firstCount * 4);
        pointCount += firstCount;
    }
    if (joinData.secondEndpointIndex == 0) {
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
        secondOutPoint->tileX = secondInPoint->tileX;
        secondOutPoint->tileY = secondInPoint->tileY;
        sourcePointIndex--;
    c2:
        if (sourcePointIndex >= 0) goto b2;
    }
    lastPoint = &destination[pointCount - 1];
    terminalPoint = &destination[pointCount];
    terminalPoint->tileX = lastPoint->tileX;
    terminalPoint->tileY = lastPoint->tileY;
    terminalPoint->endMarker = 0xff;
    EventPath_MarkBuildActivity(destinationIndex);
}
