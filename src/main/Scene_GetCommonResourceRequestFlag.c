#include "types.h"

extern struct { u8 pad[9]; u8 f9; } gEventScriptSceneTransitionAndResourceStateStorage;

u8 Scene_GetCommonResourceRequestFlag(void)
{
    return gEventScriptSceneTransitionAndResourceStateStorage.f9;
}
