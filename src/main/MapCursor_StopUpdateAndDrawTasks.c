#include "scene_runtime_tasks.h"

extern void Task_Kill(void *);

void MapCursor_StopUpdateAndDrawTasks(void)
{
    SceneRuntimeTaskControl *taskTable = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (taskTable->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR] != 0) {
        Task_Kill(taskTable->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR]);
        taskTable->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR] = 0;
    }
    if (taskTable->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR] != 0) {
        Task_Kill(taskTable->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR]);
        taskTable->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR] = 0;
    }
}
