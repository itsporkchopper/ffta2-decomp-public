#include "types.h"

extern s32 gSceneRuntimeTaskAndSharedTextureControlStorage[];

s32 Scene_GetMenuTaskHandle(void)
{
    return gSceneRuntimeTaskAndSharedTextureControlStorage[0x11];
}
