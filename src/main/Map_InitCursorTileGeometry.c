#include "types.h"
typedef struct { u8 p0[4]; u16 textureU, textureV, vertexColor; u8 fa, bandCount; u32 fc0 : 1; u32 fcr : 31; u8 q[0x20]; } MapCursorTileMergeBlockView;
typedef struct { u32 f0; u32 f4; } MapTileCellView;
extern u8 gMapCursorTileGeometryTextureNameStorage[];
extern void MI_CpuFill8(void *, s32, s32);
extern void *UiTexture_FindByName(void *);
extern u16 *UiTexture_GetRect(void *, s32);
s32 Map_InitCursorTileGeometry(MapCursorTileMergeBlockView *mergeBlock, MapTileCellView *tileCell)
{
    s32 r4, rectIndex;
    u16 *textureRect;
    MI_CpuFill8(mergeBlock, 0, 0x30);
    mergeBlock->vertexColor = 0x7fff;
    mergeBlock->fa = 0x1f;
    if (tileCell->f4 & 0x40) {
        if (tileCell->f4 & 0x100) {
            mergeBlock->bandCount = 4;
            rectIndex = 0x17;
            r4 = 5;
        } else {
            mergeBlock->bandCount = 3;
            rectIndex = 0x16;
            r4 = 4;
        }
        if (tileCell->f4 & 0x80) mergeBlock->fc0 = 1;
    } else {
        mergeBlock->bandCount = 2;
        rectIndex = 0x15;
        r4 = 3;
    }
    {
        void *textureEntry = UiTexture_FindByName(gMapCursorTileGeometryTextureNameStorage);
        if (textureEntry == 0) return 7;
        textureRect = UiTexture_GetRect(textureEntry, rectIndex);
        if (textureRect == 0) return 7;
        mergeBlock->textureU = textureRect ? textureRect[0] : 0;
        mergeBlock->textureV = textureRect ? textureRect[1] : 0;
    }
    return r4;
}
