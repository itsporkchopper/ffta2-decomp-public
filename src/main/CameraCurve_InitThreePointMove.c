#include "types.h"
typedef struct { float x, y, z, w; } F4;
typedef struct {
    F4 startPoint;
    F4 intermediatePoint;
    float destinationX, destinationY, destinationZ, s3;
    float pad[4];
    float parameter, curveEnd, parameterStep;
} O;
extern void Map_GetViewPosition(s16 *x, s16 *y);
void CameraCurve_InitThreePointMove(O *curve, s32 destinationViewX, s32 destinationViewY, s32 stepCount) {
    s16 viewX, viewY;
    s32 startViewX, startViewY;
    Map_GetViewPosition(&viewX, &viewY);
    startViewX = viewX;
    curve->startPoint.x = (float)startViewX;
    startViewY = viewY;
    curve->startPoint.y = (float)startViewY;
    curve->startPoint.z = 0.0f;
    curve->startPoint.x *= 0.1f;
    curve->startPoint.y *= 0.1f;
    if (startViewX == destinationViewX && destinationViewY == startViewY) {
        curve->intermediatePoint = curve->startPoint;
        curve->curveEnd = 1.0f;
        curve->parameter = 1.0f;
        return;
    }
    curve->destinationX = (float)destinationViewX;
    curve->destinationY = (float)destinationViewY;
    curve->destinationZ = 0.0f;
    curve->destinationX *= 0.1f;
    curve->destinationY *= 0.1f;
    curve->intermediatePoint.x = curve->startPoint.x + 0.8f * (curve->destinationX - curve->startPoint.x);
    curve->intermediatePoint.y = curve->startPoint.y + 0.8f * (curve->destinationY - curve->startPoint.y);
    curve->intermediatePoint.z = 0.0f;
    curve->parameter = 0.0f;
    curve->parameterStep = 3.0f / (float)stepCount;
    curve->parameterStep = curve->parameterStep + (3.0f - curve->parameterStep * (float)stepCount) / 3.0f;
    curve->curveEnd = 3.0f;
}
