#include "types.h"

extern void FX_DivAsync(s32, s32);
extern s32 FX_GetDivResult(void);

s32 FX_Div(s32 a, s32 b)
{
    FX_DivAsync(a, b);
    return FX_GetDivResult();
}
