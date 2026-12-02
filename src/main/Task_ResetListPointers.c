#include "task_scheduler.h"

void Task_ResetListPointers(void)
{
    gTaskListHead = 0;
    gCurrentTask = 0;
}
