#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 f6; u8 sceneMode; } gEventScriptSceneTransitionAndResourceStateStorage;

void EventScript_SetSceneMode(u8 sceneMode)
{
    gEventScriptSceneTransitionAndResourceStateStorage.sceneMode = sceneMode;
}
