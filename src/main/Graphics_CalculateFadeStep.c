#include "types.h"

extern s32 data_0212eb3c[];
extern s32 data_0212eb44[];
extern s32 _s32_div_f(s32 a, s32 b);

s32 Graphics_CalculateFadeStep(s32 a, s32 b)
{
    return _s32_div_f(data_0212eb44[a - 1] - data_0212eb3c[a - 1], b + 1);
}
