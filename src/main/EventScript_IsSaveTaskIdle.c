#include "types.h"

extern struct { u8 pad[0x48]; s32 f48; } gSceneRuntimeTaskAndSharedTextureControlStorage;

s32 EventScript_IsSaveTaskIdle(void)
{
    return gSceneRuntimeTaskAndSharedTextureControlStorage.f48 == 0;
}
