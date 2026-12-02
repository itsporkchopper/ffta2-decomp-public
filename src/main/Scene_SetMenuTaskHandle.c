#include "scene_runtime_tasks.h"

void Scene_SetMenuTaskHandle(s32 menuTaskHandle)
{
    gSceneRuntimeTaskAndSharedTextureControlStorage.taskHandles[SCENE_TASK_MENU_HANDLE] = (void *)menuTaskHandle;
}
