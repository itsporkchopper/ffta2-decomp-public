#include "task_scheduler.h"

void Task_Pause(TaskRecord *task)
{
    task->pause = 1;
    if (gCurrentTask == task) {
        task->yieldCallback(1);
    }
}
