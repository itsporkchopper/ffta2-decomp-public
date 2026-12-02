#include "types.h"
extern s32 FX_Div(s32 numerator, s32 denominator);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void Color_BlendFx32Channels(s32 *redOut, s32 *greenOut, s32 *blueOut, s32 startRedFx12, s32 startGreenFx12, s32 startBlueFx12, s32 endRedFx12, s32 endGreenFx12, s32 endBlueFx12, s32 strengthFx12)
{
    *redOut = startRedFx12 + FX_Div(fxm((endRedFx12 - startRedFx12), strengthFx12), 0x1f000);
    *greenOut = startGreenFx12 + FX_Div(fxm((endGreenFx12 - startGreenFx12), strengthFx12), 0x1f000);
    *blueOut = startBlueFx12 + FX_Div(fxm((endBlueFx12 - startBlueFx12), strengthFx12), 0x1f000);
    if (*redOut < 0) {
        *redOut = 0;
    } else if (*redOut > 0x1f000) {
        *redOut = 0x1f000;
    }
    if (*greenOut < 0) {
        *greenOut = 0;
    } else if (*greenOut > 0x1f000) {
        *greenOut = 0x1f000;
    }
    if (*blueOut < 0) {
        *blueOut = 0;
    } else if (*blueOut > 0x1f000) {
        *blueOut = 0x1f000;
    }
}
