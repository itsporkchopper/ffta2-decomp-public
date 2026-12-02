#include "scene_runtime_tasks.h"

extern void *Task_Create(s32, void *, s32, s32);
extern void SaveWrite_RunOverlayTask(void);

void EventScript_StartSaveWriteOverlayTask(void)
{
    SceneRuntimeTaskControl *runtimeTaskTable = &gSceneRuntimeTaskAndSharedTextureControlStorage;
    if (runtimeTaskTable->taskHandles[SCENE_TASK_MENU_OR_SAVE_WRITE] != 0) return;
    runtimeTaskTable->taskHandles[SCENE_TASK_MENU_OR_SAVE_WRITE] = Task_Create(5, SaveWrite_RunOverlayTask, 0x4000, 0xb0);
}
