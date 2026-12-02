#include "types.h"
extern s32 SpriteFrame_DrawUnrotated(s32 frameSet, s32 frameId, s32 drawX, s32 drawY, s16 drawZ, s32 flags, s8 g, s32 polygonId, s32 i, s32 j, s32 k);
s32 SpriteFrame_DrawAtFullAlpha(s32 frameSet, s32 frameId, s32 drawX, s32 drawY, s16 drawZ, s32 flags, s8 g, s32 polygonId)
{
    return SpriteFrame_DrawUnrotated(frameSet, frameId, drawX, drawY, drawZ, flags, g, polygonId, 0x1f, 0, 0);
}
