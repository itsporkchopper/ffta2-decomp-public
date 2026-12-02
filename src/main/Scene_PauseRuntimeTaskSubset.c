#include "scene_runtime_tasks.h"

extern void Task_Pause(void *);

void Scene_PauseRuntimeTaskSubset(s32 m)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (m == 0) {
    if (g->taskHandles[SCENE_TASK_MAP_DRAW_SCREEN_LAYERS] != 0) Task_Pause(g->taskHandles[SCENE_TASK_MAP_DRAW_SCREEN_LAYERS]);
    if (g->taskHandles[SCENE_TASK_DRAW_UI] != 0) Task_Pause(g->taskHandles[SCENE_TASK_DRAW_UI]);
    } else if (m == 1) {
    if (g->taskHandles[SCENE_TASK_BATTLE_UPDATE] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_UPDATE]);
    if (g->taskHandles[SCENE_TASK_BATTLE_SCRIPT] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_SCRIPT]);
    if (g->taskHandles[SCENE_TASK_BATTLE_DRAW] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_DRAW]);
    if (g->taskHandles[SCENE_TASK_BATTLE_BACKGROUND_WORKERS] != 0) Task_Pause(g->taskHandles[SCENE_TASK_BATTLE_BACKGROUND_WORKERS]);
    if (g->taskHandles[SCENE_TASK_MAP_UPDATE] != 0) Task_Pause(g->taskHandles[SCENE_TASK_MAP_UPDATE]);
    if (g->taskHandles[SCENE_TASK_MAP_PROJECTION] != 0) Task_Pause(g->taskHandles[SCENE_TASK_MAP_PROJECTION]);
    if (g->taskHandles[SCENE_TASK_MAP_DRAW] != 0) Task_Pause(g->taskHandles[SCENE_TASK_MAP_DRAW]);
    if (g->taskHandles[SCENE_TASK_MAP_DRAW_SCREEN_LAYERS] != 0) Task_Pause(g->taskHandles[SCENE_TASK_MAP_DRAW_SCREEN_LAYERS]);
    if (g->taskHandles[SCENE_TASK_DRAW_UI] != 0) Task_Pause(g->taskHandles[SCENE_TASK_DRAW_UI]);
    if (g->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR] != 0) Task_Pause(g->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR]);
    if (g->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR] != 0) Task_Pause(g->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR]);
    }
}
