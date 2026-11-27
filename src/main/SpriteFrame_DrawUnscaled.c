#include "types.h"
extern s32 SpriteFrame_DrawTransformed(s32 a, s32 b, s32 c, s32 d, s16 e, s32 f, s32 g, s32 h, s8 i, s32 j, u8 k, s32 l, s32 m, u16 n, s16 o, s32 p, s32 q);
s32 SpriteFrame_DrawUnscaled(s32 a, s32 b, s32 c, s32 d, s16 e, s32 f, s8 g, s32 h, u8 i, s32 j, s32 k, u16 l, s16 m)
{
    return SpriteFrame_DrawTransformed(a, b, c, d, e, 0x1000, 0x1000, f, g, h, i, j, k, l, m, 0x7fff, 0);
}
