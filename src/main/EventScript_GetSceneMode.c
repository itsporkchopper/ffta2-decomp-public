#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 f6; u8 sceneMode; } gEventScriptSceneTransitionAndResourceStateStorage;

u8 EventScript_GetSceneMode(void)
{
    return gEventScriptSceneTransitionAndResourceStateStorage.sceneMode;
}
