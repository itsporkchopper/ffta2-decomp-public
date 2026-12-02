#include "types.h"
#include "event_script_task.h"
extern s32 EventScript_GetUnitAppearanceValue(u32 unit, u32 appearanceKind);
extern void EventScript_SetUnitAppearance(u32 unit, u32 appearanceKind, u32 appearanceValue);
extern void LineStepper_Init(void *stepper, s32 startX, s32 startY, s32 endX, s32 endY);
extern void LineStepper_Step(void *stepper);
extern s32 LineStepper_IsDone(void *stepper);
void EventScript_UpdateUnitAppearanceTask(TaskRecord *task)
{
    EventScriptTaskContext *appearanceContext = task->context;
    if (appearanceContext == 0) return;
    switch (appearanceContext->state) {
    case 0: {
        s32 startValue = appearanceContext->unitAppearance.requestedStartValue;
        if (startValue == 0xff) startValue = EventScript_GetUnitAppearanceValue(appearanceContext->unit, appearanceContext->unitAppearance.appearanceKind);
        LineStepper_Init(&appearanceContext->unitAppearance.appearanceStepper, startValue, 0, appearanceContext->unitAppearance.endValue, appearanceContext->unitAppearance.stepCount);
        appearanceContext->state = 1;
        break;
    }
    case 1:
        LineStepper_Step(&appearanceContext->unitAppearance.appearanceStepper);
        EventScript_SetUnitAppearance(appearanceContext->unit, appearanceContext->unitAppearance.appearanceKind, appearanceContext->unitAppearance.appearanceStepper.currentX & 0xff);
        if (LineStepper_IsDone(&appearanceContext->unitAppearance.appearanceStepper) != 0) appearanceContext->state = 2;
        break;
    case 2:
        EventScript_FinalizeTaskContext(task);
        break;
    }
}
