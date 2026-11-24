#include "types.h"
typedef struct { u8 a, endMarker, tileX, tileY; } E;
s32 EventPath_GetNodeCount(E *points)
{
    s32 i = 0;
    goto cond;
body:
    if (points[i].endMarker == 0xff) return i;
    i++;
cond:
    if (i < 0x10) goto body;
    return -1;
}
