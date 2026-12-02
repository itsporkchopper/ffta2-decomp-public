#include "types.h"

extern void G2x_SetBlendBrightness_(u32, s32, s32);

void Graphics_SetScreenBlendBrightness(s32 blendBrightness, s32 screenSelectMask)
{
    if (blendBrightness < -16) {
        blendBrightness = -16;
    } else if (blendBrightness > 16) {
        blendBrightness = 16;
    }
    if (screenSelectMask == 0) {
        G2x_SetBlendBrightness_(0x4000050, 0x3f, 0);
        G2x_SetBlendBrightness_(0x4001050, 0x3f, 0);
        return;
    }
    if (screenSelectMask & 2) {
        G2x_SetBlendBrightness_(0x4000050, 0x3f, blendBrightness);
    }
    if (screenSelectMask & 4) {
        G2x_SetBlendBrightness_(0x4001050, 0x3f, blendBrightness);
    }
}
