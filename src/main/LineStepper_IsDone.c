#include "types.h"

typedef struct {
    s16 x0, y0, x1, y1;
    s16 sx, sy;
    s16 dx, dy;
    s16 err, half, remainingSteps;
} L;

u32 LineStepper_IsDone(L *stepper)
{
    return stepper->remainingSteps <= 0;
}
