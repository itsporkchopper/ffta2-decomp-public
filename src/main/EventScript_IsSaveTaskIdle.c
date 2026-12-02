#include "scene_runtime_tasks.h"

s32 EventScript_IsSaveTaskIdle(void)
{
    return (s32)gSceneRuntimeTaskAndSharedTextureControlStorage.taskHandles[SCENE_TASK_MENU_OR_SAVE_WRITE] == 0;
}
