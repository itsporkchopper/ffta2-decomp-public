#include "types.h"
extern s32 SpriteFrame_DrawUnrotated(s32 a, s32 b, s32 c, s32 d, s16 e, s32 f, s8 g, s32 h, s32 i, s32 j, s32 k);
s32 SpriteFrame_DrawAtFullAlpha(s32 a, s32 b, s32 c, s32 d, s16 e, s32 f, s8 g, s32 h)
{
    return SpriteFrame_DrawUnrotated(a, b, c, d, e, f, g, h, 0x1f, 0, 0);
}
