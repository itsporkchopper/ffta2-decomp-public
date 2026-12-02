#include "scene_runtime_tasks.h"

s32 Scene_GetMenuTaskHandle(void)
{
    return (s32)gSceneRuntimeTaskAndSharedTextureControlStorage.taskHandles[SCENE_TASK_MENU_HANDLE];
}
