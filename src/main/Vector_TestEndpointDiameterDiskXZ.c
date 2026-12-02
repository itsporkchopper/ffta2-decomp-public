#include "types.h"
extern void VEC_Subtract(void *firstVector, s32 secondVector, void *out);
extern s32 VEC_DotProduct(void *firstVector, void *secondVector);
typedef struct { s32 x, y, z; } FxVector3;
BOOL Vector_TestEndpointDiameterDiskXZ(void *endpointA, void *endpointB, s32 pointAddress)
{
    FxVector3 endpointDeltaA, endpointDeltaB;
    VEC_Subtract(endpointA, pointAddress, &endpointDeltaA);
    VEC_Subtract(endpointB, pointAddress, &endpointDeltaB);
    endpointDeltaA.y = 0;
    endpointDeltaB.y = 0;
    return VEC_DotProduct(&endpointDeltaA, &endpointDeltaB) <= 0;
}
