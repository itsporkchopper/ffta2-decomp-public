#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 pendingSceneRequest; u8 f8; } gEventScriptSceneTransitionAndResourceStateStorage;

u16 EventScript_GetPendingSceneRequest(void)
{
    return gEventScriptSceneTransitionAndResourceStateStorage.pendingSceneRequest;
}
