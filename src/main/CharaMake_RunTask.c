#include "task.h"

extern void Scene_SetMenuTaskHandle(s32 menuTaskHandle);
extern void CharaMake_StateStep(u32 *task);

void CharaMake_RunTask(TaskRecord *task)
{
    switch ((s32)task->context) {
    case 0:
        task->context = (void *)3;
        break;
    case 1:
        task->context = (void *)2;
        Task_Kill(task);
        Scene_SetMenuTaskHandle(0);
        break;
    default:
        CharaMake_StateStep((u32 *)task);
        break;
    }
}
