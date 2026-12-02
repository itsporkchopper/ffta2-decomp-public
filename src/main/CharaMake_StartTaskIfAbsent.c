#include "task.h"

extern s32 Scene_GetMenuTaskHandle(void);
extern void CharaMake_RunTask(TaskRecord *task);
extern void Scene_SetMenuTaskHandle(s32 menuTaskHandle);

void CharaMake_StartTaskIfAbsent(void)
{
    TaskRecord *createdTask;
    if (Scene_GetMenuTaskHandle() != 0) return;
    createdTask = Task_Create(5, (u32)CharaMake_RunTask, 0, 0xb0);
    createdTask->context = 0;
    Scene_SetMenuTaskHandle((s32)createdTask);
}
