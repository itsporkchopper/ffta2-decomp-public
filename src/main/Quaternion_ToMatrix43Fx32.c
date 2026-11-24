#include "types.h"
#pragma opt_common_subs off
#pragma opt_propagation off
typedef struct { s32 x, y, z, w; } Q;
extern s32 FX_Div(s32 a, s32 b);
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
void Quaternion_ToMatrix43Fx32(s32 *matrixOut, Q *quaternion) {
    s32 x = quaternion->x, y = quaternion->y, z = quaternion->z, w = quaternion->w;
    s32 normalizationScale = 0;
    s32 normSquared, xSquared, ySquared, zSquared, wSquared;
    s32 scaledX, scaledY, scaledZ;
    s32 wx, wy, wz;
    s32 xx, xy, xz, yy, yz, zz;
    ySquared = FM(y, y);
    xSquared = FM(x, x);
    zSquared = FM(z, z);
    wSquared = FM(w, w);
    normSquared = wSquared + (zSquared + (xSquared + ySquared));
    if (normSquared > 0) normalizationScale = FX_Div(0x2000, normSquared);
    scaledX = FM(x, normalizationScale);
    scaledY = FM(y, normalizationScale);
    scaledZ = FM(z, normalizationScale);
    wx = FM(w, scaledX);
    wy = FM(w, scaledY);
    wz = FM(w, scaledZ);
    xx = FM(x, scaledX);
    xy = FM(x, scaledY);
    xz = FM(x, scaledZ);
    yy = FM(y, scaledY);
    yz = FM(y, scaledZ);
    zz = FM(z, scaledZ);
    matrixOut[0] = 0x1000 - (yy + zz);
    matrixOut[1] = xy - wz;
    matrixOut[2] = xz + wy;
    matrixOut[3] = xy + wz;
    matrixOut[4] = 0x1000 - (xx + zz);
    matrixOut[5] = yz - wx;
    matrixOut[6] = xz - wy;
    matrixOut[7] = yz + wx;
    matrixOut[8] = 0x1000 - (xx + yy);
    matrixOut[9] = 0;
    matrixOut[10] = 0;
    matrixOut[11] = 0;
}
