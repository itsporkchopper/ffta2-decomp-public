#include "types.h"
typedef struct { u8 pad[0x478]; u32 f478; u8 pad2[0x1d]; u8 f499; } G;
extern G *gEventScriptManagerControl;
void EventScript_SetNormalSpriteAnimationStepOverride(u8 v)
{
    if (gEventScriptManagerControl != 0) gEventScriptManagerControl->f499 = v;
}
