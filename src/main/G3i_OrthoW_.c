#include "types.h"

extern void MTX_OrthoW(u32, u32, u32, u32, u32, u32, u32, u32 *);
extern void G3_LoadMtx44(u32 *);

void G3i_OrthoW_(u32 topPlane, u32 bottomPlane, u32 leftPlane, u32 rightPlane, u32 nearPlane, u32 farPlane, u32 wScale, s32 loadToGeometry, u32 *projectionMatrixOut)
{
    u32 localProjectionMatrix[16];
    if (projectionMatrixOut == 0) {
        projectionMatrixOut = localProjectionMatrix;
    }
    MTX_OrthoW(topPlane, bottomPlane, leftPlane, rightPlane, nearPlane, farPlane, wScale, projectionMatrixOut);
    if (loadToGeometry != 0) {
        *(vu32 *)0x4000440 = 0;
        G3_LoadMtx44(projectionMatrixOut);
    }
}
