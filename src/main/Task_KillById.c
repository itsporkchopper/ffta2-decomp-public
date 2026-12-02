#include "task_scheduler.h"

void Task_KillById(s32 taskId)
{
    TaskRecord *task = gTaskListHead;
    for (;;) {
        if (task == 0) return;
        if (task->id == taskId) {
            task->taskState = 1;
        }
        task = task->next;
    }
}
