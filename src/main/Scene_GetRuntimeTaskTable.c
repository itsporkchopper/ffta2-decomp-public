#include "types.h"

extern u8 gSceneRuntimeTaskAndSharedTextureControlStorage[];

u8 *Scene_GetRuntimeTaskTable(void)
{
    return gSceneRuntimeTaskAndSharedTextureControlStorage;
}
