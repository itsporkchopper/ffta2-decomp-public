#include "types.h"
u16 Color_ClampChannel(s32 v)
{
    if (v < 0) return 0;
    if (v > 0x1f) return 0x1f;
    return v;
}
