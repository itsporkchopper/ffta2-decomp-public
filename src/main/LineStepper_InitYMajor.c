#include "types.h"
typedef struct {
    s32 currentX, currentY, endX, endY;
    s32 stepX, stepY;
    s32 deltaX, deltaY;
    s32 error, halfDeltaY, remainingSteps;
} L;
void LineStepper_InitYMajor(L *stepper, s32 x0, s32 startY, s32 endX, s32 endY)
{
    stepper->currentX = x0;
    stepper->currentY = startY;
    stepper->endX = endX;
    stepper->endY = endY;
    stepper->deltaX = endX - x0;
    if (stepper->deltaX < 0) {
        stepper->deltaX = -stepper->deltaX;
        x0 = -1;
    } else {
        x0 = 1;
    }
    ((volatile L *)stepper)->stepX = x0;
    x0 = *(volatile s32 *)&endY - startY;
    stepper->deltaY = x0;
    if (stepper->deltaY < 0) {
        stepper->deltaY = -stepper->deltaY;
        x0 = -1;
    } else {
        x0 = 1;
    }
    stepper->stepY = x0;
    stepper->halfDeltaY = stepper->deltaY >> 1;
    stepper->error = 0;
    stepper->remainingSteps = stepper->deltaY;
    if (stepper->remainingSteps == 0) {
        stepper->currentX = endX;
    }
}
