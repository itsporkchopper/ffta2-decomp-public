#include "types.h"

extern s32 gSceneRuntimeTaskAndSharedTextureControlStorage[];

void Scene_SetMenuTaskHandle(s32 menuTaskHandle)
{
    gSceneRuntimeTaskAndSharedTextureControlStorage[0x11] = menuTaskHandle;
}
