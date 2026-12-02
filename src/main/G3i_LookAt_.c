#include "types.h"

extern void MTX_LookAt(u32, u32, u32, u32 *);
extern void G3_LoadMtx43(u32 *);

void G3i_LookAt_(u32 eyePosition, u32 upVector, u32 targetPosition, s32 loadToGeometry, u32 *viewMatrixOut)
{
    u32 localViewMatrix[12];
    if (viewMatrixOut == 0) {
        viewMatrixOut = localViewMatrix;
    }
    MTX_LookAt(eyePosition, upVector, targetPosition, viewMatrixOut);
    if (loadToGeometry != 0) {
        *(vu32 *)0x4000440 = 2;
        G3_LoadMtx43(viewMatrixOut);
    }
}
