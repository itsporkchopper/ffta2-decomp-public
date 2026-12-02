#include "types.h"
#include "event_script_task.h"
extern void Efx_GetCurrentResourcePositionOffset(s16 *worldOffsetXOut, s16 *worldOffsetHeightOut, s16 *worldOffsetZOut);
extern void Efx_SetCurrentResourcePositionOffset(s32 worldOffsetX, s32 worldOffsetHeight, s32 worldOffsetZ);
extern void LineStepper_Init(void *stepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void LineStepper_Step(void *stepper);
extern s32 LineStepper_IsDone(void *stepper);
void EventScript_UpdateEffectPositionOffsetTask(TaskRecord *task)
{
    EventScriptTaskContext *offsetContext = task->context;
    s16 x, y, z;
    if (offsetContext == 0) return;
    switch (offsetContext->state) {
    case 0: {
        s16 targetX, targetY, targetZ;
        s16 stepCount;
        Efx_GetCurrentResourcePositionOffset(&x, &y, &z);
        targetY = y + offsetContext->effectPositionOffset.deltaY;
        targetZ = z + offsetContext->effectPositionOffset.deltaZ;
        stepCount = offsetContext->effectPositionOffset.stepCount;
        targetX = x + offsetContext->effectPositionOffset.deltaX;
        LineStepper_Init(&offsetContext->effectPositionOffset.xStepper, x, 0, targetX, stepCount);
        LineStepper_Init(&offsetContext->effectPositionOffset.yStepper, y, 0, targetY, stepCount);
        LineStepper_Init(&offsetContext->effectPositionOffset.zStepper, z, 0, targetZ, stepCount);
        offsetContext->state = 1;
        break;
    }
    case 1:
        LineStepper_Step(&offsetContext->effectPositionOffset.xStepper);
        LineStepper_Step(&offsetContext->effectPositionOffset.yStepper);
        LineStepper_Step(&offsetContext->effectPositionOffset.zStepper);
        Efx_SetCurrentResourcePositionOffset(offsetContext->effectPositionOffset.xStepper.currentX, offsetContext->effectPositionOffset.yStepper.currentX, offsetContext->effectPositionOffset.zStepper.currentX);
        if (LineStepper_IsDone(&offsetContext->effectPositionOffset.xStepper) == 0) return;
        if (LineStepper_IsDone(&offsetContext->effectPositionOffset.yStepper) == 0) return;
        if (LineStepper_IsDone(&offsetContext->effectPositionOffset.zStepper) != 0) offsetContext->state = 2;
        break;
    case 2:
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
