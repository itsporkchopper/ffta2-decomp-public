#include "types.h"

typedef struct {
    s16 currentX, currentY, endX, endY;
    s16 stepX, stepY;
    s16 deltaX, deltaY;
    s16 error, halfDeltaY, remainingSteps;
} L;

void LineStepper_Init(L *stepper, s16 startX, s16 startY, s16 endX, s16 endY)
{
    s32 signedDelta;
    stepper->currentX = startX;
    stepper->currentY = startY;
    stepper->endX = endX;
    stepper->endY = endY;
    stepper->deltaX = endX - startX;
    signedDelta = stepper->deltaX;
    if (signedDelta < 0) { stepper->deltaX = -signedDelta; stepper->stepX = -1; } else { stepper->stepX = 1; }
    stepper->deltaY = endY - startY;
    signedDelta = stepper->deltaY;
    if (signedDelta < 0) { stepper->deltaY = -signedDelta; stepper->stepY = -1; } else { stepper->stepY = 1; }
    stepper->halfDeltaY = stepper->deltaY >> 1;
    stepper->error = 0;
    stepper->remainingSteps = stepper->deltaY;
    if (stepper->remainingSteps == 0) {
        stepper->currentX = endX;
    }
}
