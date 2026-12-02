#include "scene_runtime_tasks.h"

extern void Task_Pause(void *);

void Scene_PauseBattleRuntimeTasks(void)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (g->taskHandles[SCENE_TASK_BATTLE_UPDATE] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_UPDATE]);
    if (g->taskHandles[SCENE_TASK_BATTLE_SCRIPT] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_SCRIPT]);
    if (g->taskHandles[SCENE_TASK_BATTLE_DRAW] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_DRAW]);
    if (g->taskHandles[SCENE_TASK_BATTLE_BACKGROUND_WORKERS] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_BACKGROUND_WORKERS]);
}
