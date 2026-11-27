#include "types.h"
void Color_ResetRgbaToWhite(u8 *p)
{
    if (p == 0) {
        return;
    }
    p[0] = 0x1f;
    p[1] = 0x1f;
    p[2] = 0x1f;
    p[3] = 0x1f;
}
