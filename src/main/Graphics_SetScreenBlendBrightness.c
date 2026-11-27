#include "types.h"

extern void G2x_SetBlendBrightness_(u32, s32, s32);

void Graphics_SetScreenBlendBrightness(s32 a, s32 m)
{
    if (a < -16) {
        a = -16;
    } else if (a > 16) {
        a = 16;
    }
    if (m == 0) {
        G2x_SetBlendBrightness_(0x4000050, 0x3f, 0);
        G2x_SetBlendBrightness_(0x4001050, 0x3f, 0);
        return;
    }
    if (m & 2) {
        G2x_SetBlendBrightness_(0x4000050, 0x3f, a);
    }
    if (m & 4) {
        G2x_SetBlendBrightness_(0x4001050, 0x3f, a);
    }
}
