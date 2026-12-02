#include "scene_runtime_tasks.h"

extern void *Task_Create(s32, void *, s32, s32);
extern void MapCursor_UpdateTask(void);
extern void MapCursor_DrawGlobal(void);

void MapCursor_EnsureUpdateAndDrawTasks(void)
{
    SceneRuntimeTaskControl *taskTable = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (taskTable->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR] == 0) {
        taskTable->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR] = Task_Create(6, MapCursor_UpdateTask, 0, 0xac);
    }
    if (taskTable->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR] == 0) {
        taskTable->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR] = Task_Create(6, MapCursor_DrawGlobal, 0, 0xb6);
    }
}
