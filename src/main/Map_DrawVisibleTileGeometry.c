#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off


typedef struct { u8 lo : 4; u8 hi : 4; } MapHighlightPackedNibbleView;
typedef struct { s16 left, top, right, bottom; } MapHighlightViewportRect16;
typedef struct { s16 baseDepth; u16 largerDepthBias : 1; } MapHighlightMergeCellView;
typedef struct {
    u32 polygonMode; u8 alpha; u8 pad[7];
    u32 textureFormat, textureCoordinateGeneration, textureWidthCode, textureHeightCode, textureRepeatMode, textureFlipMode, paletteZeroTransparent, textureAddress, paletteFormat, paletteAddress;
} MapHighlightMaterialView;
typedef struct {
    s16 x, y;
    u16 textureU, textureV, vertexColorBgr555;
    u8 fa, bandCount;
    u32 w;
    MapHighlightMergeCellView mergeCells[4][2];
} MapHighlightMergeBlockView;
typedef struct { u8 widthTiles, heightTiles; u16 pad[4]; u16 highlightTileCount; } MapHighlightGridHeaderPrefix;
typedef struct { u8 p[0x20]; } Pp;
typedef struct { Pp *p; } Gp;
typedef struct { u8 pad[8]; u8 packedHalfBandDepthControls[2]; u8 pad2[2]; } MapHighlightCellDepthControlView;

extern u8 *gMapControl;
extern void *Map_ConfigureTileHighlightTexture(MapHighlightMaterialView *, void *);
extern u8 *Map_GetTileByteGridCell(void *, u32, u32);
extern void Map_ApplyTileHighlightPalette(void *, void *, MapHighlightMaterialView *, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern u8 Map_GetTileHeight(s32, s32);
extern void Map_TileToWorldPosition(s16 *, s16 *, s16 *, s32, s32, s32);
extern MapHighlightCellDepthControlView *Map_GetCell(void *, u32, u32);
extern s32 Map_InitTileHighlightGeometry(MapHighlightMergeBlockView *, MapHighlightCellDepthControlView *, s32);
extern BOOL Map_IntersectsViewportRectangle(void *, void *);
extern void Map_EmitMergedTileQuads(s32, MapHighlightMergeBlockView *, s32);

void Map_DrawVisibleTileGeometry(MapHighlightGridHeaderPrefix *highlightGridHeader, void *tileData)
{
    MapHighlightMaterialView highlightMaterial;
    MapHighlightMergeBlockView mergeBlock;
    MapHighlightGridHeaderPrefix *highlightGrid;
    void *tileDataForLookup;
    u32 processedHighlightTileCount;
    s32 geometryInitResult;
    void *highlightTexture;
    s16 worldX;
    s16 worldHeight;
    s16 worldZ;
    MapHighlightViewportRect16 tileBounds;
    s32 tileHeight;
    u8 tileX;
    u8 *tileCodeByte;
    MapHighlightCellDepthControlView *tileCell;
    u8 tileY, halfIndex, bandIndex;

    highlightGrid = highlightGridHeader;
    tileDataForLookup = tileData;
    processedHighlightTileCount = 0;
    highlightTexture = Map_ConfigureTileHighlightTexture(&highlightMaterial, highlightGrid);
    if (highlightTexture == 0) return;
    *(vu32 *)0x40004a8 = (highlightMaterial.textureAddress >> 3) | (highlightMaterial.textureFormat << 26) | (highlightMaterial.textureCoordinateGeneration << 30) | (highlightMaterial.textureWidthCode << 20)
        | (highlightMaterial.textureHeightCode << 23) | (highlightMaterial.textureRepeatMode << 16) | (highlightMaterial.textureFlipMode << 18) | (highlightMaterial.paletteZeroTransparent << 29);
    *(vu32 *)0x40004a4 = (highlightMaterial.alpha << 16) | ((highlightMaterial.polygonMode << 4) | 0xc0);
    *(vu32 *)0x4000480 = 0x7fff;
    tileY = 0;
    goto ycond;
ybody:
    tileX = 0;
    goto xcond;
xbody:
    tileCodeByte = Map_GetTileByteGridCell(highlightGrid, tileX, tileY);
    if (tileCodeByte == 0) goto xnext;
    if (((MapHighlightPackedNibbleView *)tileCodeByte)->lo == 0) goto xnext;
    Map_ApplyTileHighlightPalette(highlightGrid, highlightTexture, &highlightMaterial, ((MapHighlightPackedNibbleView *)tileCodeByte)->lo);
    MI_CpuFill8(&mergeBlock, 0, 0x30);
    mergeBlock.vertexColorBgr555 = 0x7fff;
    mergeBlock.fa = 0x1f;
    tileHeight = Map_GetTileHeight(tileX, tileY);
    Map_TileToWorldPosition(&worldX, &worldHeight, &worldZ, tileX, tileHeight, tileY);
    tileCell = Map_GetCell(tileDataForLookup, tileX, tileY);
    geometryInitResult = Map_InitTileHighlightGeometry(&mergeBlock, tileCell, ((MapHighlightPackedNibbleView *)tileCodeByte)->lo);
    halfIndex = 0;
    goto rowcond;
rowbody:
    bandIndex = 0;
    goto colcond;
colbody:
    worldX = (((MapHighlightPackedNibbleView *)&tileCell->packedHalfBandDepthControls[halfIndex])->lo & (1 << bandIndex)) ? (s16)(((tileX + 1) << 5) + 0x10) : (s16)((tileX << 5) + 0x10);
    mergeBlock.mergeCells[bandIndex][halfIndex].baseDepth = worldX + worldZ;
    if (((MapHighlightPackedNibbleView *)&tileCell->packedHalfBandDepthControls[halfIndex])->hi & (1 << bandIndex)) {
        mergeBlock.mergeCells[bandIndex][halfIndex].largerDepthBias = 1;
    }
    bandIndex++;
colcond:
    if (bandIndex < mergeBlock.bandCount) goto colbody;
    halfIndex++;
rowcond:
    if (halfIndex < 2) goto rowbody;
    worldX = (tileX << 5) + 0x10;
    mergeBlock.x = (worldX - worldZ) >> 1;
    mergeBlock.y = ((worldX + worldZ) >> 2) - (worldHeight >> 1);
    mergeBlock.x += 0x200;
    mergeBlock.y += 0x100;
    mergeBlock.x -= 0x10;
    mergeBlock.y -= 8;
    tileBounds.left = mergeBlock.x;
    tileBounds.top = mergeBlock.y;
    tileBounds.right = mergeBlock.x + 0x20;
    tileBounds.bottom = mergeBlock.y + mergeBlock.bandCount * 8;
    if (Map_IntersectsViewportRectangle(gMapControl + 0x20, &tileBounds) == 0) goto xnext;
    Map_EmitMergedTileQuads(geometryInitResult, &mergeBlock, 0);
    processedHighlightTileCount = (u16)(processedHighlightTileCount + 1);
    if (processedHighlightTileCount == highlightGrid->highlightTileCount) return;
xnext:
    tileX++;
xcond:
    if (tileX < highlightGrid->widthTiles) goto xbody;
    tileY++;
ycond:
    if (tileY < highlightGrid->heightTiles) goto ybody;
}
