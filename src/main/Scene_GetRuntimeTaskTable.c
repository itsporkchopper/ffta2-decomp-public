#include "scene_runtime_tasks.h"

SceneRuntimeTaskControl *Scene_GetRuntimeTaskTable(void)
{
    return &gSceneRuntimeTaskAndSharedTextureControlStorage;
}
