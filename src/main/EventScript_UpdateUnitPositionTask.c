#include "types.h"
#include "event_script_task.h"
extern void UnitActor_GetWorldPositionByUnit(u32 unit, s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut);
extern void UnitActor_SetWorldPositionByUnit(u32 unit, s32 worldX, s32 worldHeight, s32 worldZ);
extern s32 FX_Sqrt(s32 radicand);
extern s32 _s32_div_f(s32 dividend, s32 divisor);
extern void LineStepper_Init(void *stepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void LineStepper_Step(void *stepper);
extern s32 LineStepper_IsDone(void *stepper);
void EventScript_UpdateUnitPositionTask(TaskRecord *task)
{
    EventScriptTaskContext *positionContext = task->context;
    s16 x, y, z;
    if (positionContext == 0) return;
    switch (positionContext->state) {
    case 0: {
        s16 targetX, targetY, targetZ;
        s16 stepCount;
        UnitActor_GetWorldPositionByUnit(positionContext->unit, &x, &y, &z);
        targetX = x + positionContext->unitPosition.deltaX;
        targetY = y + positionContext->unitPosition.deltaY;
        targetZ = z + positionContext->unitPosition.deltaZ;
        if (positionContext->unitPosition.stepCountFromDistance == 0) {
            stepCount = positionContext->unitPosition.stepCountOrStepDistance;
        } else {
            s32 dist = FX_Sqrt(((targetX - x) * (targetX - x) + (targetY - y) * (targetY - y) + (targetZ - z) * (targetZ - z)) << 12);
            stepCount = _s32_div_f(dist / 4096, positionContext->unitPosition.stepCountOrStepDistance);
        }
        LineStepper_Init(&positionContext->unitPosition.xStepper, x, 0, targetX, stepCount);
        LineStepper_Init(&positionContext->unitPosition.yStepper, y, 0, targetY, stepCount);
        LineStepper_Init(&positionContext->unitPosition.zStepper, z, 0, targetZ, stepCount);
        positionContext->state = 1;
        break;
    }
    case 1:
        LineStepper_Step(&positionContext->unitPosition.xStepper);
        LineStepper_Step(&positionContext->unitPosition.yStepper);
        LineStepper_Step(&positionContext->unitPosition.zStepper);
        UnitActor_SetWorldPositionByUnit(positionContext->unit, positionContext->unitPosition.xStepper.currentX, positionContext->unitPosition.yStepper.currentX, positionContext->unitPosition.zStepper.currentX);
        if (LineStepper_IsDone(&positionContext->unitPosition.xStepper) == 0) return;
        if (LineStepper_IsDone(&positionContext->unitPosition.yStepper) == 0) return;
        if (LineStepper_IsDone(&positionContext->unitPosition.zStepper) != 0) positionContext->state = 2;
        break;
    case 2:
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
