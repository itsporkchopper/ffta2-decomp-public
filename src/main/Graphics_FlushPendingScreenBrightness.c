#include "types.h"

extern struct { u8 pad[0x2c0]; s32 f2c0; s8 f2c4; u8 p2[3]; s32 f2c8; s8 f2cc; } gGraphicsCurrentScreenFadeValues;
extern void Graphics_SetScreenBlendBrightness(s32 a, s32 b);

void Graphics_FlushPendingScreenBrightness(void)
{
    if (gGraphicsCurrentScreenFadeValues.f2c0 != 0) {
        gGraphicsCurrentScreenFadeValues.f2c0 = 0;
        Graphics_SetScreenBlendBrightness(gGraphicsCurrentScreenFadeValues.f2c4, 2);
    }
    if (gGraphicsCurrentScreenFadeValues.f2c8 != 0) {
        gGraphicsCurrentScreenFadeValues.f2c8 = 0;
        Graphics_SetScreenBlendBrightness(gGraphicsCurrentScreenFadeValues.f2cc, 4);
    }
}
