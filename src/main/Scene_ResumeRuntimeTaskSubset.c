#include "scene_runtime_tasks.h"

extern void Task_Resume(void *);

void Scene_ResumeRuntimeTaskSubset(s32 m)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    s32 i;
    if (m == 3) {
        i = 0;
        goto cond;
    body:
        if (g->taskHandles[i] != 0) Task_Resume(g->taskHandles[i]);
        i++;
    cond:
        if (i < SCENE_RUNTIME_TASK_COUNT) goto body;
    } else if (m == 2) {
        if (g->taskHandles[SCENE_TASK_BATTLE_UPDATE] != 0) Task_Resume(g->taskHandles[SCENE_TASK_BATTLE_UPDATE]);
    }
}
