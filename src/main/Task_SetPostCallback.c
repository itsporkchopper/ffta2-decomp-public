#include "task_scheduler.h"

void Task_SetPostCallback(TaskRecord *task, TaskCallback callback)
{
    ((StackfulTaskRecord *)task)->postResumeCallback = callback;
}
