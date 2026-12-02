#include "task.h"

void Task_Kill(TaskRecord *task)
{
    task->taskState = 1;
}
