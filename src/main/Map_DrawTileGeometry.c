#include "types.h"
typedef struct { u32 polygonMode; u8 alpha; u8 p5[7]; u32 textureFormat, f10, textureWidthCode, textureHeightCode, f1c, f20, f24, textureAddress, paletteFormat, paletteAddress; } MapCursorTileMaterialView;
typedef struct { u16 b0 : 1; u16 r : 15; } W;
typedef struct { s16 baseDepth; u16 largerDepthBias : 1; } MapCursorTileMergeCellView;
typedef struct { s16 x, y; u16 textureU, textureV, vertexColor; u8 fa, bandCount; u32 textureUFlipControl; MapCursorTileMergeCellView mergeCells[4][2]; } MapCursorTileMergeBlockView;
typedef struct { u8 rightEdgeMask : 4; u8 largerDepthBiasMask : 4; } MapCursorTileNibbleView;
extern s32 Map_ConfigureCursorTileTexture(MapCursorTileMaterialView *);
extern s32 Map_GetTileHeight(s32, s32);
extern void Map_TileToWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
extern void *Map_GetCell(void *, s32, s32);
extern s32 Map_InitCursorTileGeometry(MapCursorTileMergeBlockView *, u8 *);
extern void Map_EmitMergedTileQuads(s32, MapCursorTileMergeBlockView *, s32);

#pragma opt_strength_reduction off
#pragma opt_loop_invariants off
void Map_DrawTileGeometry(u8 *tileCoordinates, void *tileDataSection)
{
    MapCursorTileMaterialView tileMaterial;
    MapCursorTileMergeBlockView mergeBlock;
    s16 worldX;
    s16 worldHeight;
    s16 worldZ;
    s32 res;
    MapCursorTileNibbleView *tileCellData;
    u8 halfIndex;
    u8 bandIndex;
    s32 tileY;
    if (Map_ConfigureCursorTileTexture(&tileMaterial) == 0) return;
    *(vu32 *)0x40004a8 = (tileMaterial.textureAddress >> 3) | (tileMaterial.textureFormat << 26) | (tileMaterial.f10 << 30) | (tileMaterial.textureWidthCode << 20) | (tileMaterial.textureHeightCode << 23) | (tileMaterial.f1c << 16) | (tileMaterial.f20 << 18) | (tileMaterial.f24 << 29);
    *(vu32 *)0x40004ac = tileMaterial.paletteAddress >> (4 - (tileMaterial.paletteFormat == 2));
    *(vu32 *)0x40004a4 = (tileMaterial.alpha << 16) | ((tileMaterial.polygonMode << 4) | 0xc0);
    *(vu32 *)0x4000480 = 0x7fff;
    tileY = tileCoordinates[1];
    res = Map_GetTileHeight(tileCoordinates[0], tileY);
    Map_TileToWorldPosition(&worldX, &worldHeight, &worldZ, tileCoordinates[0], res, tileY);
    tileCellData = (MapCursorTileNibbleView *)Map_GetCell(tileDataSection, tileCoordinates[0], tileCoordinates[1]);
    res = Map_InitCursorTileGeometry(&mergeBlock, (u8 *)tileCellData);
    halfIndex = 0;
    goto c1;
b1:
    bandIndex = 0;
    goto c2;
b2:
    {
        s32 c;
        if (((MapCursorTileNibbleView *)((u8 *)tileCellData + 8))[halfIndex].rightEdgeMask & (1 << bandIndex)) worldX = (tileCoordinates[0] + 1) * 32 + 0x10; else worldX = tileCoordinates[0] * 32 + 0x10;
    }
    mergeBlock.mergeCells[bandIndex][halfIndex].baseDepth = worldX + worldZ;
    if (((MapCursorTileNibbleView *)((u8 *)tileCellData + 8))[halfIndex].largerDepthBiasMask & (1 << bandIndex)) mergeBlock.mergeCells[bandIndex][halfIndex].largerDepthBias = 1;
    bandIndex++;
c2:
    if (bandIndex < mergeBlock.bandCount) goto b2;
    halfIndex++;
c1:
    if (halfIndex < 2) goto b1;
    worldX = tileCoordinates[0] * 32 + 0x10;
    mergeBlock.x = (worldX - worldZ) >> 1;
    mergeBlock.y = ((worldX + worldZ) >> 2) - (worldHeight >> 1);
    mergeBlock.x += 0x200;
    mergeBlock.y += 0x100;
    mergeBlock.x -= 0x10;
    mergeBlock.y -= 8;
    Map_EmitMergedTileQuads(res, &mergeBlock, 0);
}
