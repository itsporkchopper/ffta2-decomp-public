#include "scene_runtime_tasks.h"

extern s32 Scene_GetCurrentId(void);
extern void *Task_Create(s32, void *, s32, s32);
extern void Battle_UpdateRuntimeTask(void);
extern void Battle_RunScriptTask(void);
extern void Battle_DrawTask(void);
extern void Battle_QueueBackgroundWorkersTask(void);
extern void Map_UpdateTask(void);
extern void Map_SetupProjectionTask(void);
extern void Graphics_SubmitFrameCommandsTask(void);
extern void Map_DrawTask(void);
extern void Map_DrawScreenLayersTask(void);
extern void Scene_UpdateUiTask(void);
extern void Scene_DrawUiTask(void);
extern void GraphicsTransferQueue_FreeDeferredSourcesTask(void);
extern void Efx_UpdateFrameTask(void);
extern void Scene3D_SetupProjection(void);
extern void AuctionSub_RunOverlayTask(void);
extern void Shop_RunOverlayTask(void);
extern void MenuWidget_RunHostListOverlayTask(void);
extern void MenuWidget_RunCompositeListOverlayTask(void);
extern void Wireless_RunOverlayTask(void);
extern void MapCursor_UpdateTask(void);
extern void MapCursor_DrawGlobal(void);

void Scene_StartRuntimeTasks(s32 m)
{
    SceneRuntimeTaskControl *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    s32 currentId = Scene_GetCurrentId();
    if (currentId == 2) {
        g->taskHandles[SCENE_TASK_BATTLE_UPDATE] = Task_Create(6, Battle_UpdateRuntimeTask, 0, 0xaa);
        g->taskHandles[SCENE_TASK_BATTLE_SCRIPT] = Task_Create(6, Battle_RunScriptTask, 0x2000, 0xa8);
        g->taskHandles[SCENE_TASK_BATTLE_DRAW] = Task_Create(6, Battle_DrawTask, 0, 0xb5);
        g->taskHandles[SCENE_TASK_BATTLE_BACKGROUND_WORKERS] = Task_Create(6, Battle_QueueBackgroundWorkersTask, 0, 0xab);
    }
    if (currentId != 7 && currentId != 10) {
        g->taskHandles[SCENE_TASK_MAP_UPDATE] = Task_Create(6, Map_UpdateTask, 0, 0xa6);
        g->taskHandles[SCENE_TASK_MAP_PROJECTION] = Task_Create(6, Map_SetupProjectionTask, 0, 0xb2);
        g->taskHandles[SCENE_TASK_SUBMIT_FRAME_COMMANDS] = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xb8);
        g->taskHandles[SCENE_TASK_MAP_DRAW] = Task_Create(6, Map_DrawTask, 0, 0xb4);
        g->taskHandles[SCENE_TASK_MAP_DRAW_SCREEN_LAYERS] = Task_Create(6, Map_DrawScreenLayersTask, 0, 0xb3);
    }
    g->taskHandles[SCENE_TASK_UPDATE_UI] = Task_Create(0, Scene_UpdateUiTask, 0, 0xaf);
    g->taskHandles[SCENE_TASK_DRAW_UI] = Task_Create(0, Scene_DrawUiTask, 0, 0xb9);
    g->taskHandles[SCENE_TASK_FREE_DEFERRED_GRAPHICS_SOURCES] = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xbb);
    g->taskHandles[SCENE_TASK_UPDATE_EFFECTS] = Task_Create(4, Efx_UpdateFrameTask, 0, 0xad);
    g->taskHandles[SCENE_TASK_SETUP_3D_PROJECTION] = Task_Create(4, Scene3D_SetupProjection, 0, 0xb7);
    if (currentId == 7 || currentId == 10) return;
    switch (m) {
    case 2:
        g->taskHandles[SCENE_TASK_MODE_OVERLAY] = Task_Create(6, AuctionSub_RunOverlayTask, 0x1000, 0xb0);
        return;
    case 3:
        g->taskHandles[SCENE_TASK_MODE_OVERLAY] = Task_Create(6, Shop_RunOverlayTask, 0x1000, 0xb0);
        return;
    case 4:
        g->taskHandles[SCENE_TASK_MODE_OVERLAY] = Task_Create(6, MenuWidget_RunHostListOverlayTask, 0, 0xb0);
        return;
    case 5:
        break;
    case 6:
        g->taskHandles[SCENE_TASK_MODE_OVERLAY] = Task_Create(6, MenuWidget_RunCompositeListOverlayTask, 0, 0xb0);
        return;
    case 7:
        g->taskHandles[SCENE_TASK_MODE_OVERLAY] = Task_Create(6, Wireless_RunOverlayTask, 0x2000, 0xb0);
        return;
    case 8:
    default:
        g->taskHandles[SCENE_TASK_UPDATE_MAP_CURSOR] = Task_Create(6, MapCursor_UpdateTask, 0, 0xac);
        g->taskHandles[SCENE_TASK_DRAW_MAP_CURSOR] = Task_Create(6, MapCursor_DrawGlobal, 0, 0xb6);
        return;
    }
}
