#include "types.h"

extern struct { u8 pad[4]; s16 f4; u16 pendingSceneRequest; u8 f8; } gEventScriptSceneTransitionAndResourceStateStorage;

void EventScript_SetPendingSceneRequest(u16 pendingSceneRequest)
{
    gEventScriptSceneTransitionAndResourceStateStorage.pendingSceneRequest = pendingSceneRequest;
}
