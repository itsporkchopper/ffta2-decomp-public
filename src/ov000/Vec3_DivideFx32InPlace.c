#include "types.h"
extern s32 FX_Div(s32, s32);

void Vec3_DivideFx32InPlace(s32 *v, s32 k)
{
    v[0] = FX_Div(v[0], k);
    v[1] = FX_Div(v[1], k);
    v[2] = FX_Div(v[2], k);
}
