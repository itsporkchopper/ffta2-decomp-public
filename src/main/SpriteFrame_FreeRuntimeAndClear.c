#include "types.h"
extern void SpriteFrame_FreeRuntime(s32 *frameRuntime);
void SpriteFrame_FreeRuntimeAndClear(s32 **frameRuntimeStorage)
{
    s32 *frameRuntime = *frameRuntimeStorage;
    if (frameRuntime == 0) {
        return;
    }
    SpriteFrame_FreeRuntime(frameRuntime);
    *frameRuntimeStorage = 0;
}
