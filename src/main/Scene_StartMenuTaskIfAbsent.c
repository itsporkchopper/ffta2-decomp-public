#include "scene_runtime_tasks.h"
#include "task.h"

extern void Scene_RunMenuTaskThunk(void *task);

void Scene_StartMenuTaskIfAbsent(void)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (g->taskHandles[SCENE_TASK_MENU_OR_SAVE_WRITE] != 0) return;
    g->taskHandles[SCENE_TASK_MENU_OR_SAVE_WRITE] = Task_Create(5, (u32)Scene_RunMenuTaskThunk, 0x2000, 0xb0);
}
