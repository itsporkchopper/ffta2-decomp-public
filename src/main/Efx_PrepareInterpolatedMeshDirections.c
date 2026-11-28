#include "types.h"
#pragma opt_propagation off

typedef struct { s32 x, y, z, w; } EfxMeshDirectionStrideView;

extern u32 FX_Sqrt(s32);
extern s32 _s32_div_f(s32, s32);

void Efx_PrepareInterpolatedMeshDirections(EfxMeshDirectionStrideView *firstDirections, EfxMeshDirectionStrideView *secondDirections, EfxMeshDirectionStrideView *directionsOut, s32 directionCount, s32 firstMeshWeightFx12) {
    s32 directionIndex = 0;
    s32 secondMeshWeightFx12 = (s32)(0x1000u - (u32)firstMeshWeightFx12);
    goto cond;
body:
    {
        s32 x, y, z, inverseLengthQuotient, squaredLengthWord;
        u32 secondXWord = (u32)secondDirections->x;
        u32 firstXWord = (u32)firstDirections->x;
        s32 weightedSecondXWord = (s32)(secondXWord * (u32)secondMeshWeightFx12);
        u32 firstZWord;
        secondDirections++;
        y = (s32)((u32)firstDirections->y * (u32)firstMeshWeightFx12 + (u32)weightedSecondXWord) >> 12;
        x = (s32)(firstXWord * (u32)firstMeshWeightFx12 + (u32)weightedSecondXWord) >> 12;
        firstZWord = (u32)firstDirections->z;
        z = (s32)(firstZWord * (u32)firstMeshWeightFx12 + (u32)weightedSecondXWord) >> 12;
        squaredLengthWord = (s32)((u32)x * (u32)x);
        squaredLengthWord = (s32)((u32)y * (u32)y + (u32)squaredLengthWord);
        squaredLengthWord = (s32)((u32)z * (u32)z + (u32)squaredLengthWord);
        inverseLengthQuotient = _s32_div_f(0x1000, FX_Sqrt(squaredLengthWord >> 12));
        directionsOut->x = x * inverseLengthQuotient;
        directionsOut->y = y * inverseLengthQuotient;
        directionsOut->z = z * inverseLengthQuotient;
    }
    directionIndex++;
    firstDirections++;
    directionsOut++;
cond:
    if (directionIndex < directionCount) goto body;
}
