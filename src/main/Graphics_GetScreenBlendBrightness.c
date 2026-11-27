#include "types.h"

extern struct { u8 pad[0x2c4]; s8 f2c4; u8 p[7]; s8 f2cc; } gGraphicsCurrentScreenFadeValues;

s32 Graphics_GetScreenBlendBrightness(s32 n)
{
    switch (n) {
    case 1:
        return gGraphicsCurrentScreenFadeValues.f2c4;
    case 2:
        return gGraphicsCurrentScreenFadeValues.f2cc;
    default:
        return 0;
    }
}
