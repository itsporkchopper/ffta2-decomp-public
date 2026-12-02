#include "types.h"
extern s32 SpriteFrame_DrawUnscaled(s32 frameSet, s32 frameId, s32 drawX, s32 drawY, s16 drawZ, s32 flags, s8 g, s32 polygonId, u8 i, s32 j, s32 k, s32 rotation, s32 verticalOffset);
s32 SpriteFrame_DrawUnrotated(s32 frameSet, s32 frameId, s32 drawX, s32 drawY, s16 drawZ, s32 flags, s8 g, s32 polygonId, u8 alpha, s32 usePieceDepth, s32 pieceDepths)
{
    return SpriteFrame_DrawUnscaled(frameSet, frameId, drawX, drawY, drawZ, flags, g, polygonId, alpha, usePieceDepth, pieceDepths, 0, 8);
}
