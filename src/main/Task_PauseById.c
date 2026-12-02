#include "task_scheduler.h"

void Task_PauseById(s32 id)
{
    TaskRecord *task = gTaskListHead;
    for (;;) {
        if (task == 0) return;
        if (task->id == id) {
            task->pause = 1;
        }
        task = task->next;
    }
}
