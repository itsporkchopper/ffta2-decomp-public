#include "types.h"
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
#pragma opt_lifetimes off
extern void EventPath_MarkBuildActivity();
extern u8 *EventPath_GetBuffer();
extern void MI_CpuFill8();
void EventPath_BuildStraight(u32 pathIndex, u8 startX, u8 startY, u8 endX, u8 endY)
{
    s8 coordinate;
    u8 *path;
    u8 *point;
    s8 lastX;
    s8 lastY;
    s32 pointCount;
    s32 axisDistance;
    if (startX != endX && startY != endY) return;
    if (startX == endX && startY == endY) return;
    EventPath_MarkBuildActivity(pathIndex);
    path = EventPath_GetBuffer(pathIndex);
    MI_CpuFill8(path, 0, 0x40);
    pointCount = 0;
    lastY = 0;
    lastX = 0;
    if (startX == endX) {
        axisDistance = endY - startY;
        if (axisDistance < 0) axisDistance = -axisDistance;
        if (axisDistance > 15) return;
        if (startY > endY) {
            { coordinate = startY;
            goto c1;
        b1:
            point = path + pointCount * 4;
            point[2] = startX;
            point[3] = coordinate;
            lastX = startX;
            lastY = coordinate;
            pointCount++;
            coordinate--;
        c1:
            if (coordinate >= endY) goto b1;
            }
        } else {
            { coordinate = startY;
            goto c2;
        b2:
            point = path + pointCount * 4;
            point[2] = startX;
            point[3] = coordinate;
            lastX = startX;
            lastY = coordinate;
            pointCount++;
            coordinate++;
        c2:
            if (coordinate <= endY) goto b2;
            }
        }
    } else {
    endY = startY;
    if (startY == endY) {
        axisDistance = endX - startX;
        if (axisDistance < 0) axisDistance = -axisDistance;
        if (axisDistance > 15) return;
        if (startX > endX) {
            { coordinate = startX;
            goto c3;
        b3:
            point = path + pointCount * 4;
            point[2] = coordinate;
            point[3] = startY;
            lastX = coordinate;
            lastY = startY;
            pointCount++;
            coordinate--;
        c3:
            if (coordinate >= endX) goto b3;
            }
        } else {
            { coordinate = startX;
            goto c4;
        b4:
            point = path + pointCount * 4;
            point[2] = coordinate;
            point[3] = startY;
            lastX = coordinate;
            lastY = startY;
            pointCount++;
            coordinate++;
        c4:
            if (coordinate <= endX) goto b4;
            }
        }
    }
    }
    point = path + pointCount * 4;
    point[2] = lastX;
    point[3] = lastY;
    point[1] = 0xff;
}
