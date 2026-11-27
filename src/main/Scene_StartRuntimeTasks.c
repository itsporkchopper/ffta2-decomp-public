#include "types.h"

typedef struct { void *p[0x18]; } G;
extern G gSceneRuntimeTaskAndSharedTextureControlStorage;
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
    G *g = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    s32 r = Scene_GetCurrentId();
    if (r == 2) {
        g->p[0] = Task_Create(6, Battle_UpdateRuntimeTask, 0, 0xaa);
        g->p[1] = Task_Create(6, Battle_RunScriptTask, 0x2000, 0xa8);
        g->p[2] = Task_Create(6, Battle_DrawTask, 0, 0xb5);
        g->p[3] = Task_Create(6, Battle_QueueBackgroundWorkersTask, 0, 0xab);
    }
    if (r != 7 && r != 10) {
        g->p[4] = Task_Create(6, Map_UpdateTask, 0, 0xa6);
        g->p[5] = Task_Create(6, Map_SetupProjectionTask, 0, 0xb2);
        g->p[6] = Task_Create(6, Graphics_SubmitFrameCommandsTask, 0, 0xb8);
        g->p[7] = Task_Create(6, Map_DrawTask, 0, 0xb4);
        g->p[8] = Task_Create(6, Map_DrawScreenLayersTask, 0, 0xb3);
    }
    g->p[9] = Task_Create(0, Scene_UpdateUiTask, 0, 0xaf);
    g->p[10] = Task_Create(0, Scene_DrawUiTask, 0, 0xb9);
    g->p[11] = Task_Create(6, GraphicsTransferQueue_FreeDeferredSourcesTask, 0, 0xbb);
    g->p[12] = Task_Create(4, Efx_UpdateFrameTask, 0, 0xad);
    g->p[13] = Task_Create(4, Scene3D_SetupProjection, 0, 0xb7);
    if (r == 7 || r == 10) return;
    switch (m) {
    case 2:
        g->p[14] = Task_Create(6, AuctionSub_RunOverlayTask, 0x1000, 0xb0);
        return;
    case 3:
        g->p[14] = Task_Create(6, Shop_RunOverlayTask, 0x1000, 0xb0);
        return;
    case 4:
        g->p[14] = Task_Create(6, MenuWidget_RunHostListOverlayTask, 0, 0xb0);
        return;
    case 5:
        break;
    case 6:
        g->p[14] = Task_Create(6, MenuWidget_RunCompositeListOverlayTask, 0, 0xb0);
        return;
    case 7:
        g->p[14] = Task_Create(6, Wireless_RunOverlayTask, 0x2000, 0xb0);
        return;
    case 8:
    default:
        g->p[15] = Task_Create(6, MapCursor_UpdateTask, 0, 0xac);
        g->p[16] = Task_Create(6, MapCursor_DrawGlobal, 0, 0xb6);
        return;
    }
}
