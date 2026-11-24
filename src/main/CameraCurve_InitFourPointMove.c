#include "types.h"
typedef struct { float x, y, z, w; } F4;
typedef struct {
    F4 startPoint;
    F4 firstIntermediate;
    F4 secondIntermediate;
    F4 destinationPoint;
    float parameter, curveEnd, parameterStep;
} O;
extern void Map_GetViewPosition(s16 *x, s16 *y);
extern s32 abs(s32 x);
void CameraCurve_InitFourPointMove(O *curve, s32 destinationViewX, s32 destinationViewY, s32 stepCount) {
    s16 viewX, viewY;
    s32 startViewY, startViewX;
    s32 distanceY, distanceX, maxAxisDistance;
    Map_GetViewPosition(&viewX, &viewY);
    startViewX = viewX;
    curve->startPoint.x = (float)startViewX;
    startViewY = viewY;
    curve->startPoint.y = (float)startViewY;
    curve->startPoint.z = 0.0f;
    curve->startPoint.x *= 0.1f;
    curve->startPoint.y *= 0.1f;
    if (startViewX == destinationViewX && destinationViewY == startViewY) {
        curve->firstIntermediate = curve->startPoint;
        curve->curveEnd = 1.0f;
        curve->parameter = 1.0f;
        return;
    }
    distanceY = abs(destinationViewY - startViewY);
    distanceX = abs(destinationViewX - startViewX);
    maxAxisDistance = distanceX;
    if (maxAxisDistance < distanceY) maxAxisDistance = distanceY;
    if (stepCount > maxAxisDistance) {
        stepCount = maxAxisDistance;
        if (maxAxisDistance == 0) stepCount = 1;
    }
    curve->destinationPoint.x = (float)destinationViewX;
    curve->destinationPoint.y = (float)destinationViewY;
    curve->destinationPoint.z = 0.0f;
    curve->destinationPoint.x *= 0.1f;
    curve->destinationPoint.y *= 0.1f;
    curve->firstIntermediate.x = curve->startPoint.x + 0.2f * (curve->destinationPoint.x - curve->startPoint.x);
    curve->firstIntermediate.y = curve->startPoint.y + 0.2f * (curve->destinationPoint.y - curve->startPoint.y);
    curve->firstIntermediate.z = 0.0f;
    curve->secondIntermediate.x = curve->startPoint.x + 0.8f * (curve->destinationPoint.x - curve->startPoint.x);
    curve->secondIntermediate.y = curve->startPoint.y + 0.8f * (curve->destinationPoint.y - curve->startPoint.y);
    curve->secondIntermediate.z = 0.0f;
    curve->parameter = 0.0f;
    curve->parameterStep = 4.0f / (float)stepCount;
    curve->parameterStep = curve->parameterStep + (4.0f - curve->parameterStep * (float)stepCount) / 4.0f;
    curve->curveEnd = 4.0f;
}
