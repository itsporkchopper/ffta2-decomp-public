#include "task.h"

void Task_Resume(TaskRecord *task)
{
    task->pause = 0;
}
