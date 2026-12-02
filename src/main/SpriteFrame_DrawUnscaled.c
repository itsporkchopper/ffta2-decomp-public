#include "types.h"
extern s32 SpriteFrame_DrawTransformed(s32 frameSet, s32 frameId, s32 drawX, s32 drawY, s16 drawZ, s32 scaleX, s32 scaleY, s32 flags, s8 i, s32 j, u8 k, s32 usePieceDepth, s32 pieceDepths, u16 n, s16 verticalOffset, s32 color, s32 depthOffset);
s32 SpriteFrame_DrawUnscaled(s32 frameSet, s32 frameId, s32 drawX, s32 drawY, s16 drawZ, s32 flags, s8 g, s32 polygonId, u8 alpha, s32 usePieceDepth, s32 pieceDepths, u16 rotation, s16 verticalOffset)
{
    return SpriteFrame_DrawTransformed(frameSet, frameId, drawX, drawY, drawZ, 0x1000, 0x1000, flags, g, polygonId, alpha, usePieceDepth, pieceDepths, rotation, verticalOffset, 0x7fff, 0);
}
