#include "task_scheduler.h"

void Task_WaitForInputOrTimeout(TaskRecord *task, u16 timeoutFrames, u16 buttonMask, s16 inputWaitTaskId, void *hitRects)
{
    TaskInputWaitState waitState;
    Task_Create(5, (u32)Task_ResumeAfterInputOrTimeout, 0x100, inputWaitTaskId)->context = &waitState;
    waitState.waitingTask = task;
    waitState.timeoutFrames = timeoutFrames;
    waitState.buttonMask = buttonMask;
    waitState.hitRects = hitRects;
    Task_Pause(task);
    task->yieldCallback(1);
}
