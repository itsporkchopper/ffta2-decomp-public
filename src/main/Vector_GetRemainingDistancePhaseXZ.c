#include "types.h"
extern s32 VEC_Distance(void *firstVector, void *secondVector);
extern s32 FX_Div(s32 numerator, s32 denominator);
typedef struct { s32 x, y, z; } FxVector3;
s32 Vector_GetRemainingDistancePhaseXZ(s32 totalDistance, FxVector3 *startPosition, FxVector3 *currentPosition)
{
    FxVector3 startXZ, currentXZ;
    startXZ = *startPosition;
    currentXZ = *currentPosition;
    startXZ.y = 0;
    currentXZ.y = 0;
    return (FX_Div(totalDistance - VEC_Distance(&startXZ, &currentXZ), 0x10000) >> 12) & 3;
}
