#include "types.h"

extern s32 gGraphicsCurrentScreenFadeValues[];
extern s32 gGraphicsTargetScreenFadeValues[];
extern s32 _s32_div_f(s32 a, s32 b);

s32 Graphics_CalculateFadeStep(s32 a, s32 b)
{
    return _s32_div_f(gGraphicsTargetScreenFadeValues[a - 1] - gGraphicsCurrentScreenFadeValues[a - 1], b + 1);
}
