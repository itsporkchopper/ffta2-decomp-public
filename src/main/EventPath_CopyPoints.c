#pragma opt_lifetimes off
#include "types.h"
#pragma opt_strength_reduction off
extern u8 *EventPath_GetBuffer();
extern void MI_CpuFill8();
typedef struct { u8 a, endMarker, tileX, tileY; } E;
u32 EventPath_CopyPoints(E *destination, u32 pathIndex, s32 reverseOrder)
{
    E *source;
    s32 i;
    s32 pointCount;
    s32 lastX;
    s32 lastY;
    source = (E *)EventPath_GetBuffer(pathIndex);
    MI_CpuFill8(destination, 0, 0x40);
    if (reverseOrder != 0) {
        pointCount = 0;
        lastX = pointCount;
        lastY = pointCount;
        i = pointCount;
        goto c1;
    b1:
        if (source[i].endMarker == 0xff) {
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
            E *point = &source[pointCount - i - 1];
            destination->tileX = point->tileX;
            destination->tileY = point->tileY;
            lastX = (s8)destination->tileX;
            lastY = (s8)destination->tileY;
            destination++;
            i++;
        }
    c2:
        if (i < pointCount) goto b2;
        destination->tileX = lastX;
        destination->tileY = lastY;
        destination->endMarker = 0xff;
    } else {
        i = 0;
        goto c3;
    b3:
        destination->tileX = source->tileX;
        destination->tileY = source->tileY;
        if (source->endMarker == 0xff) {
            destination->endMarker = 0xff;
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
