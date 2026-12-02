#include "types.h"

extern void FX_DivAsync(s32, s32);
extern s32 FX_GetDivResult(void);

s32 FX_Div(s32 numerator, s32 denominator)
{
    FX_DivAsync(numerator, denominator);
    return FX_GetDivResult();
}
