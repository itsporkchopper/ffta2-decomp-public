#include "types.h"

typedef struct {
    s16 currentX, currentY, x1, y1;
    s16 stepX, stepY;
    s16 deltaX, deltaY;
    s16 error, halfDeltaY, remainingSteps;
} L;

void LineStepper_Step(L *stepper)
{
    if (stepper->remainingSteps <= 0) {
        return;
    }
    stepper->remainingSteps--;
    stepper->currentY = stepper->currentY + stepper->stepY;
    stepper->error = stepper->error + stepper->deltaX;
    goto cond;
body:
    stepper->currentX = stepper->currentX + stepper->stepX;
    stepper->error = stepper->error - stepper->deltaY;
cond:
    if (stepper->error >= stepper->deltaY) goto body;
    if (stepper->halfDeltaY <= 0) {
        return;
    }
    if (stepper->error < stepper->halfDeltaY) {
        return;
    }
    stepper->error = stepper->error - stepper->deltaY;
    stepper->currentX = stepper->currentX + stepper->stepX;
}
