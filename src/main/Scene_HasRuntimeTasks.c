#include "scene_runtime_tasks.h"

s32 Scene_HasRuntimeTasks(void)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    s32 i = 0;
    goto cond;
body:
    if (g->taskHandles[i] != 0) return 1;
    i++;
cond:
    if (i < SCENE_RUNTIME_TASK_COUNT) goto body;
    return 0;
}
