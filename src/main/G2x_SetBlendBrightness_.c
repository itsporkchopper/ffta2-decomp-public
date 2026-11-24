#include "types.h"

void G2x_SetBlendBrightness_(u16 *p, u32 a, s32 b)
{
    if (b < 0) {
        p[0] = a | 0xc0;
        p[2] = -b;
        return;
    }
    p[0] = a | 0x80;
    p[2] = b;
}
