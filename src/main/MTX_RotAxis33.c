#include "types.h"
void MTX_RotAxis33(s32 *matrixOut, const s32 *axis, s32 sinVal, s32 cosVal)
{
    s64 oneMinusCos, sinValue, axisX, axisY, axisZ;
    s32 xy, yz, zx, xs, ys, zs;

    oneMinusCos = (s64)(0x1000 - cosVal);
    axisX = axis[0];
    axisY = axis[1];
    axisZ = axis[2];
    sinValue = sinVal;

    matrixOut[0] = (s32)((axisX * axisX * oneMinusCos) >> 24) - -cosVal;
    xy = (s32)((oneMinusCos * axisX * axisY) >> 24);
    xs = (s32)((sinValue * axisX) >> 12);
    matrixOut[4] = (s32)((axisY * axisY * oneMinusCos) >> 24) - -cosVal;
    matrixOut[8] = (s32)((axisZ * axisZ * oneMinusCos) >> 24) - -cosVal;
    zs = (s32)((sinValue * axisZ) >> 12);
    matrixOut[1] = xy + zs;
    matrixOut[3] = xy - zs;
    zx = (s32)((oneMinusCos * axisX * axisZ) >> 24);
    ys = (s32)((sinValue * axisY) >> 12);
    matrixOut[2] = zx - ys;
    matrixOut[6] = zx + ys;
    yz = (s32)((oneMinusCos * axisY * axisZ) >> 24);
    matrixOut[5] = yz + xs;
    matrixOut[7] = yz - xs;
}
