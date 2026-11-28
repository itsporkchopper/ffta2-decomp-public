#include "types.h"
typedef struct { u8 pad[0x478]; u32 f478; u8 pad2[0x1d]; u8 normalSpriteAnimationStepOverride; } G;
extern G *gEventScriptManagerControl;
void EventScript_SetNormalSpriteAnimationStepOverride(u8 animationStepOverride)
{
    if (gEventScriptManagerControl != 0) gEventScriptManagerControl->normalSpriteAnimationStepOverride = animationStepOverride;
}
