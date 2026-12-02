#include "types.h"
typedef struct {
    s32 currentX, currentY, x1, y1;
    s32 stepX, stepY;
    s32 deltaX, deltaY;
    s32 error, halfDeltaY, remainingSteps;
} L;
void LineStepper_StepYMajor(L *stepper)
{
    if (stepper->remainingSteps <= 0) {
        return;
    }
    stepper->remainingSteps--;
    stepper->currentY += stepper->stepY;
    stepper->error += stepper->deltaX;
    goto c;
b:
    stepper->currentX += stepper->stepX;
    stepper->error -= stepper->deltaY;
c:
    if (stepper->error >= stepper->deltaY) goto b;
    if (stepper->halfDeltaY <= 0) {
        return;
    }
    if (stepper->error < stepper->halfDeltaY) {
        return;
    }
    stepper->error = stepper->error - stepper->deltaY;
    stepper->currentX += stepper->stepX;
}
