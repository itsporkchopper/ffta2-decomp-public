#include "scene_runtime_tasks.h"

extern void Task_Kill(void *);

void Scene_StopRuntimeTasks(void)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    s32 i = 0;
    void *z = 0;
    goto cond;
body:
    if (g->taskHandles[i] != 0) {
        Task_Kill(g->taskHandles[i]);
        g->taskHandles[i] = z;
    }
    i++;
cond:
    if (i < SCENE_RUNTIME_TASK_COUNT) goto body;
}
