#include "types.h"
extern s32 FX_Div(s32, s32);

void Vec3_DivideFx32InPlace(s32 *vector, s32 k)
{
    vector[0] = FX_Div(vector[0], k);
    vector[1] = FX_Div(vector[1], k);
    vector[2] = FX_Div(vector[2], k);
}
