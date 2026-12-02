#include "obj_window.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
extern s32 EventMessage_GetTokenAdvance(u8 *encodedToken, s32 unused);
extern s32 Text_IsControlCode(s32 encodedByte);
void Obj_InitializeTileTextTransferLayout(ObjTileText *tileTextObject, s32 glyphAdvanceReduction, s32 unused, u8 *encodedLine)
{
    s32 i;
    s32 lineWidthPixels;
    s32 controlCodeCount;
    u8 totalTokenAdvance;
    s32 lineIndex;
    s32 tileY, tileX;
    lineWidthPixels = 0;
    i = totalTokenAdvance = controlCodeCount = 0;
    tileTextObject->lineCount = 2;
    goto cond;
body:
    totalTokenAdvance = totalTokenAdvance + EventMessage_GetTokenAdvance(encodedLine + i, 0);
    if (Text_IsControlCode(encodedLine[i]) != 0) {
        i++;
        controlCodeCount++;
    }
    i++;
cond:
    if (i < tileTextObject->encodedByteCount) goto body;
    {
        s32 v = (u8)(totalTokenAdvance - glyphAdvanceReduction * (tileTextObject->encodedByteCount - 1 - controlCodeCount));
        if (v != 0) lineWidthPixels = v;
    }
    if ((lineWidthPixels & 7) == 0) tileTextObject->rowTileCount = (lineWidthPixels >> 3) + 1; else tileTextObject->rowTileCount = (lineWidthPixels >> 3) + 2;
    tileY = tileTextObject->base.y;
    tileX = tileTextObject->base.x;
    tileTextObject->tilemapTransferOffsets[0] = ((((tileY >> 3) + ((tileY & 7) >> 2)) << 5) + (tileX >> 3)) << 1;
    lineIndex = 1;
    goto c2;
b2:
    /* tilemapTransferOffsets[k] = [k - 1] + 0x40; the array spelling allocates registers differently */
    *(u32 *)((u8 *)tileTextObject + lineIndex * 4 + 0x374) = *(u32 *)((u8 *)tileTextObject + (lineIndex - 1) * 4 + 0x374) + 0x40;
    lineIndex++;
c2:
    if (lineIndex < tileTextObject->lineCount) goto b2;
}
