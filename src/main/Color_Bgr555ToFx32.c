#include "types.h"
void Color_Bgr555ToFx32(u32 color, s32 *redOut, s32 *greenOut, s32 *blueOut)
{
    *redOut = (color & 0x1f) << 12;
    *greenOut = ((s32)(color & 0x3e0) >> 5) << 12;
    *blueOut = ((s32)(color & 0x7c00) >> 10) << 12;
}
