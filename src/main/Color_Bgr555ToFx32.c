#include "types.h"
void Color_Bgr555ToFx32(u32 c, s32 *r, s32 *g, s32 *b)
{
    *r = (c & 0x1f) << 12;
    *g = ((s32)(c & 0x3e0) >> 5) << 12;
    *b = ((s32)(c & 0x7c00) >> 10) << 12;
}
