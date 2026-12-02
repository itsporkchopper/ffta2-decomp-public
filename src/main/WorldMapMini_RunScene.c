#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } WorldMapMiniTaskView;
extern char abs_00000006[];
extern void Overlay_LoadSlot(s32);
extern s32 WorldMapMini_Run(WorldMapMiniTaskView *);
extern void Overlay_UnloadCurrent(void);
extern s32 EventScript_QueueSceneEntry(s32 entryIndex);
extern void Scene_RequestChange(u32 sceneId);
void WorldMapMini_RunScene(WorldMapMiniTaskView *task)
{
    s32 runResult;
    Overlay_LoadSlot((s32)abs_00000006);
    runResult = WorldMapMini_Run(task);
    Overlay_UnloadCurrent();
    Scene_RequestChange(EventScript_QueueSceneEntry(runResult == 2 ? 2 : 6));
    for (;;) {
        task->yieldCallback(1);
    }
}
