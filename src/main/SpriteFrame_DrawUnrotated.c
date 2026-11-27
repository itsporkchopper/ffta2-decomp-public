#include "types.h"
extern s32 SpriteFrame_DrawUnscaled(s32 a, s32 b, s32 c, s32 d, s16 e, s32 f, s8 g, s32 h, u8 i, s32 j, s32 k, s32 l, s32 m);
s32 SpriteFrame_DrawUnrotated(s32 a, s32 b, s32 c, s32 d, s16 e, s32 f, s8 g, s32 h, u8 i, s32 j, s32 k)
{
    return SpriteFrame_DrawUnscaled(a, b, c, d, e, f, g, h, i, j, k, 0, 8);
}
