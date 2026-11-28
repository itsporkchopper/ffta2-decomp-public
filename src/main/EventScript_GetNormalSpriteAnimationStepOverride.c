#include "types.h"
typedef struct { u8 pad[0x478]; u32 f478; u8 pad2[0x1d]; u8 normalSpriteAnimationStepOverride; } G;
extern G *gEventScriptManagerControl;
u8 EventScript_GetNormalSpriteAnimationStepOverride(void)
{
    if (gEventScriptManagerControl != 0) return gEventScriptManagerControl->normalSpriteAnimationStepOverride;
    return 0;
}
