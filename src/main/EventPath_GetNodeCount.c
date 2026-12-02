#include "event_path.h"
s32 EventPath_GetNodeCount(EventPathPoint *points)
{
    s32 i = 0;
    goto cond;
body:
    if (points[i].opcode == 0xff) return i;
    i++;
cond:
    if (i < 0x10) goto body;
    return -1;
}
