#include "types.h"

typedef struct G {
    u8 pad0[8];
    s32 f8;
    s32 fc;
    s32 f10;
    s32 f14;
    u8 pad1[0x2d0 - 0x18];
    u32 b0 : 1;
    u32 b1 : 1;
    u32 b2 : 1;
} G;

extern G gGraphicsCurrentScreenFadeValues;
extern s32 Graphics_CalculateFadeStep(s32 a, s32 b);

void Graphics_ConfigureScreenBrightnessFade(u32 mask, s32 unused, s32 v, s32 w)
{
    if (mask & 1) {
        if (gGraphicsCurrentScreenFadeValues.b1) {
            gGraphicsCurrentScreenFadeValues.b1 = 0;
        } else {
            gGraphicsCurrentScreenFadeValues.f8 = v;
            gGraphicsCurrentScreenFadeValues.f10 = Graphics_CalculateFadeStep(1, w);
            gGraphicsCurrentScreenFadeValues.b0 = 0;
        }
    }
    if (mask & 2) {
        if (gGraphicsCurrentScreenFadeValues.b2) {
            gGraphicsCurrentScreenFadeValues.b2 = 0;
            return;
        }
        gGraphicsCurrentScreenFadeValues.fc = v;
        gGraphicsCurrentScreenFadeValues.f14 = Graphics_CalculateFadeStep(2, w);
    }
}
