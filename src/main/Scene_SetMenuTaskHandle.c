#include "types.h"

extern s32 gSceneRuntimeTaskAndSharedTextureControlStorage[];

void Scene_SetMenuTaskHandle(s32 v)
{
    gSceneRuntimeTaskAndSharedTextureControlStorage[0x11] = v;
}
