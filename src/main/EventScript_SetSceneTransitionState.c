#include "types.h"

extern struct { u8 pad[4]; s16 f4; s16 f6; u8 f8; } gEventScriptSceneTransitionAndResourceStateStorage;

void EventScript_SetSceneTransitionState(s16 v)
{
    gEventScriptSceneTransitionAndResourceStateStorage.f4 = v;
}
