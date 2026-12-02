#pragma opt_lifetimes off
#include "event_path.h"
#pragma opt_strength_reduction off
extern void MI_CpuFill8();
u32 EventPath_CopyPoints(EventPathPoint *destination, u32 pathIndex, s32 reverseOrder)
{
    EventPathPoint *source;
    s32 i;
    s32 pointCount;
    s32 lastX;
    s32 lastY;
    source = EventPath_GetBuffer(pathIndex);
    MI_CpuFill8(destination, 0, 0x40);
    if (reverseOrder != 0) {
        pointCount = 0;
        lastX = pointCount;
        lastY = pointCount;
        i = pointCount;
        goto c1;
    b1:
        if (source[i].opcode == 0xff) {
            pointCount = i;
            goto d1;
        }
        i++;
    c1:
        if (i < 0x10) goto b1;
    d1:
        i = 0;
        goto c2;
    b2:
        {
            EventPathPoint *point = &source[pointCount - i - 1];
            destination->destinationTileX = point->destinationTileX;
            destination->destinationTileY = point->destinationTileY;
            lastX = (s8)destination->destinationTileX;
            lastY = (s8)destination->destinationTileY;
            destination++;
            i++;
        }
    c2:
        if (i < pointCount) goto b2;
        destination->destinationTileX = lastX;
        destination->destinationTileY = lastY;
        destination->opcode = 0xff;
    } else {
        i = 0;
        goto c3;
    b3:
        destination->destinationTileX = source->destinationTileX;
        destination->destinationTileY = source->destinationTileY;
        if (source->opcode == 0xff) {
            destination->opcode = 0xff;
            goto end;
        }
        source++;
        destination++;
        i++;
    c3:
        if (i < 0x10) goto b3;
    }
end:
    return 1;
}
