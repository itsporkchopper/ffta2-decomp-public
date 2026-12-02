#include "types.h"

extern void FX_InvAsync(s32);
extern s64 FX_GetDivResultFx64c(void);

void MTX_OrthoW(s32 topPlane, s32 bottomPlane, s32 leftPlane, s32 rightPlane, s32 nearPlane, s32 farPlane, s32 wScale, s32 *projectionMatrixOut)
{
    s64 horizontalReciprocalFx64c, verticalReciprocalFx64c, depthReciprocalFx64c;

    FX_InvAsync(rightPlane - leftPlane);
    projectionMatrixOut[1] = 0;
    projectionMatrixOut[2] = 0;
    projectionMatrixOut[3] = 0;
    projectionMatrixOut[4] = 0;
    projectionMatrixOut[6] = 0;
    projectionMatrixOut[7] = 0;
    projectionMatrixOut[8] = 0;
    projectionMatrixOut[9] = 0;
    projectionMatrixOut[11] = 0;
    projectionMatrixOut[15] = wScale;
    horizontalReciprocalFx64c = FX_GetDivResultFx64c();
    *(volatile u64 *)0x04000290 = (u64)0x1000 << 32;
    *(volatile u64 *)0x04000298 = (u64)(u32)(topPlane - bottomPlane);
    if (wScale != 0x1000) {
        horizontalReciprocalFx64c = horizontalReciprocalFx64c * wScale / 0x1000;
    }
    projectionMatrixOut[0] = (s32)(((horizontalReciprocalFx64c << 13) + 0x80000000LL) >> 32);
    verticalReciprocalFx64c = FX_GetDivResultFx64c();
    *(volatile u64 *)0x04000290 = (u64)0x1000 << 32;
    *(volatile u64 *)0x04000298 = (u64)(u32)(nearPlane - farPlane);
    if (wScale != 0x1000) {
        verticalReciprocalFx64c = verticalReciprocalFx64c * wScale / 0x1000;
    }
    projectionMatrixOut[5] = (s32)(((verticalReciprocalFx64c << 13) + 0x80000000LL) >> 32);
    depthReciprocalFx64c = FX_GetDivResultFx64c();
    if (wScale != 0x1000) {
        depthReciprocalFx64c = depthReciprocalFx64c * wScale / 0x1000;
    }
    projectionMatrixOut[10] = (s32)(((depthReciprocalFx64c << 13) + 0x80000000LL) >> 32);
    projectionMatrixOut[12] = (s32)((horizontalReciprocalFx64c * -(rightPlane + leftPlane) + 0x80000000LL) >> 32);
    projectionMatrixOut[13] = (s32)((verticalReciprocalFx64c * -(topPlane + bottomPlane) + 0x80000000LL) >> 32);
    projectionMatrixOut[14] = (s32)((depthReciprocalFx64c * (farPlane + nearPlane) + 0x80000000LL) >> 32);
}
