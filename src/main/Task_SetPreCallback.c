#include "task_scheduler.h"

void Task_SetPreCallback(TaskRecord *task, TaskCallback callback)
{
    ((StackfulTaskRecord *)task)->preResumeCallback = callback;
}
