#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_propagation off
#pragma opt_lifetimes off
extern u8 *EventPath_GetBuffer();
extern void EventPath_FindSharedEndpoint();
extern void MI_CpuCopy8();
extern void MI_CpuFill8();
extern s32 EventPath_GetNodeCount();
extern void func_020915b8();
typedef struct { u8 a, endMarker, tileX, tileY; } E;
typedef struct { u8 firstEndpointIndex, secondEndpointIndex; E secondPathCopy[16]; E firstPathCopy[16]; } L;
void EventPath_Concatenate(u32 destinationIndex, u32 firstSourceIndex, u32 secondSourceIndex)
{
    L joinData;
    E *firstPath;
    E *secondPath;
    E *destination;
    E *firstCopy;
    E *secondCopy;
    E *firstOutPoint;
    E *firstInPoint;
    E *secondInPoint;
    E *secondOutPoint;
    E *lastPoint;
    E *terminalPoint;
    s32 pointCount;
    s32 firstCount;
    s32 secondCount;
    s32 i;
    firstPath = (E *)EventPath_GetBuffer(firstSourceIndex);
    secondPath = (E *)EventPath_GetBuffer(secondSourceIndex);
    EventPath_FindSharedEndpoint(&joinData, firstPath, secondPath);
    MI_CpuCopy8(firstPath, joinData.firstPathCopy, 0x40);
    MI_CpuCopy8(secondPath, joinData.secondPathCopy, 0x40);
    destination = (E *)EventPath_GetBuffer(destinationIndex);
    MI_CpuFill8(destination, 0, 0x40);
    firstCount = EventPath_GetNodeCount(joinData.firstPathCopy);
    secondCount = EventPath_GetNodeCount(joinData.secondPathCopy);
    pointCount = 0;
    if (joinData.firstEndpointIndex == 0) {
        i = firstCount - 1;
        goto c1;
    b1:
        firstCopy = joinData.firstPathCopy;
        firstInPoint = &firstCopy[i];
        firstOutPoint = &destination[pointCount];
        pointCount++;
        firstOutPoint->tileX = firstInPoint->tileX;
        firstOutPoint->tileY = firstInPoint->tileY;
        i--;
    c1:
        if (i >= 0) goto b1;
    } else {
        MI_CpuCopy8(joinData.firstPathCopy, &destination[pointCount], firstCount * 4);
        pointCount += firstCount;
    }
    if (joinData.secondEndpointIndex == 0) {
        MI_CpuCopy8(&joinData.secondPathCopy[1], &destination[pointCount], secondCount * 4 - 1);
        pointCount += secondCount - 1;
    } else {
        i = secondCount - 2;
        goto c2;
    b2:
        secondCopy = joinData.secondPathCopy;
        secondInPoint = &secondCopy[i];
        secondOutPoint = &destination[pointCount];
        pointCount++;
        secondOutPoint->tileX = secondInPoint->tileX;
        secondOutPoint->tileY = secondInPoint->tileY;
        i--;
    c2:
        if (i >= 0) goto b2;
    }
    lastPoint = &destination[pointCount - 1];
    terminalPoint = &destination[pointCount];
    terminalPoint->tileX = lastPoint->tileX;
    terminalPoint->tileY = lastPoint->tileY;
    terminalPoint->endMarker = 0xff;
    func_020915b8(destinationIndex);
}
