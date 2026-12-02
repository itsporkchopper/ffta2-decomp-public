#include "types.h"

extern void MI_CpuFill8(void *, s32, s32);
extern u8 gMapTileHighlightGeometryTextureNameStorage[];
extern u16 *UiTexture_FindByName(u8 *);
extern u16 *UiTexture_GetRect(u16 *, s32);

typedef struct {
    u8 pad0[4];
    u16 textureU, textureV, vertexColorBgr555;
    u8 fa, bandCount;
    u32 flag : 1;
} MapHighlightMergeBlockView;

typedef struct { u8 pad[4]; u32 f4; } MapTileCellView;

s32 Map_InitTileHighlightGeometry(MapHighlightMergeBlockView *mergeBlock, MapTileCellView *tileCell)
{
    s32 b, rectIndex;
    u16 *r;
    MI_CpuFill8(mergeBlock, 0, 0x30);
    mergeBlock->vertexColorBgr555 = 0x7fff;
    mergeBlock->fa = 0x1f;
    if (tileCell->f4 & 0x40) {
        if (tileCell->f4 & 0x100) {
            mergeBlock->bandCount = 4;
            rectIndex = 0x14;
            b = 2;
        } else {
            mergeBlock->bandCount = 3;
            rectIndex = 0x13;
            b = 1;
        }
        if (tileCell->f4 & 0x80) {
            mergeBlock->flag = 1;
        }
    } else {
        mergeBlock->bandCount = 2;
        rectIndex = 0x12;
        b = 0;
    }
    r = UiTexture_FindByName(gMapTileHighlightGeometryTextureNameStorage);
    if (r == 0) return 7;
    r = UiTexture_GetRect(r, rectIndex);
    if (r == 0) return 7;
    mergeBlock->textureU = r ? r[0] : 0;
    mergeBlock->textureV = r ? r[1] : 0;
    return b;
}
