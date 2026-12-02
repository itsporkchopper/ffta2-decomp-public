#include "types.h"
typedef struct { s32 x, y, z, w; } FxVector4;
typedef struct { FxVector4 r[4]; } FxMatrix44;
extern void MTX_Identity44_(FxMatrix44 *);
extern void Vec3_NormalizeWithZeroW(FxVector4 *);
extern void Vec3_CrossProductFx32(FxVector4 *, FxVector4 *, FxVector4 *);

void Mtx_BuildBasisFromZDirection(FxMatrix44 *out, FxVector4 *direction, FxVector4 *referenceVectorInOut)
{
    FxVector4 t;
    FxMatrix44 basisMatrix;
    FxVector4 crossVector;
    FxVector4 normalizedDirection;
    FxVector4 referenceVector;

    referenceVector = *referenceVectorInOut;
    normalizedDirection = *direction;
    MTX_Identity44_(&basisMatrix);
    if (direction->x == 0 && direction->y == 0 && direction->z == 0) {
        goto done;
    }
    Vec3_NormalizeWithZeroW(&normalizedDirection);
    Vec3_CrossProductFx32(&referenceVector, &normalizedDirection, &crossVector);
    if (crossVector.x == 0 && crossVector.y == 0 && crossVector.z == 0) {
        basisMatrix.r[0].x = 0;
        basisMatrix.r[0].z = normalizedDirection.y;
        basisMatrix.r[1].x = normalizedDirection.y;
        basisMatrix.r[1].y = 0;
        basisMatrix.r[2] = normalizedDirection;
        *referenceVectorInOut = basisMatrix.r[1];
    } else {
        Vec3_NormalizeWithZeroW(&crossVector);
        Vec3_CrossProductFx32(&normalizedDirection, &crossVector, &referenceVector);
        basisMatrix.r[0] = crossVector;
        t = referenceVector;
        basisMatrix.r[1] = t;
        basisMatrix.r[2] = normalizedDirection;
        *referenceVectorInOut = t;
    }
done:
    *out = basisMatrix;
}
