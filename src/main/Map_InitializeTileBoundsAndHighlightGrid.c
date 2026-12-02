#pragma opt_common_subs off
#pragma opt_loop_invariants off
#pragma opt_common_subs off
#include "types.h"
typedef struct { u8 widthTiles, heightTiles; u8 pad2[2]; u8 boundsMinTileX, boundsMinTileY, boundsWidthTiles, boundsHeightTiles; u8 minHighlightTileHeight, maxHighlightTileHeight; u8 pada[2]; void *highlightCodeGrid; } MapHighlightGridHeader;
typedef struct { u8 pad[8]; u8 widthTiles, heightTiles; } MapTileDataSectionPrefixView;
extern s32 Map_IsTileDataReady(void);
extern void MI_CpuFill8(void *, s32, s32);
extern BOOL Map_IsTileAllowedForCursorBounds(u32, u32);
extern BOOL Map_IsTileAllowedForHighlightBounds(u32, u32);
extern u32 Map_GetTileHeight(u32, u32);
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
void Map_InitializeTileBoundsAndHighlightGrid(MapHighlightGridHeader *highlightGrid, MapTileDataSectionPrefixView *tileDataSection)
{
    u8 x;
    u8 y;
    u32 minTileX;
    u32 maxTileX;
    u32 minTileY;
    u32 maxTileY;
    s32 gridByteCount;
    u32 tileHeight;
    void *codeGrid;
    minTileX = 0x20;
    maxTileX = 0;
    minTileY = minTileX;
    maxTileY = maxTileX;
    if (Map_IsTileDataReady() == 0) return;
    MI_CpuFill8(highlightGrid, 0, 0x10);
    highlightGrid->widthTiles = tileDataSection->widthTiles;
    highlightGrid->heightTiles = tileDataSection->heightTiles;
    highlightGrid->minHighlightTileHeight = minTileX;
    highlightGrid->maxHighlightTileHeight = maxTileX;
    y = 0;
    goto cy;
by:
    x = 0;
    goto cx;
bx:
    if (Map_IsTileAllowedForCursorBounds(x, y) != 0) {
        if (x < minTileX) minTileX = x;
        if (x > maxTileX) maxTileX = x;
        if (y < minTileY) minTileY = y;
        if (y > maxTileY) maxTileY = y;
        if (Map_IsTileAllowedForHighlightBounds(x, y) != 0) {
            tileHeight = Map_GetTileHeight(x, y);
            if (tileHeight < highlightGrid->minHighlightTileHeight) highlightGrid->minHighlightTileHeight = tileHeight;
            if (tileHeight > highlightGrid->maxHighlightTileHeight) highlightGrid->maxHighlightTileHeight = tileHeight;
        }
    }
    x++;
cx:
    if (x < highlightGrid->widthTiles) goto bx;
    y++;
cy:
    if (y < highlightGrid->heightTiles) goto by;
    highlightGrid->boundsMinTileX = minTileX;
    highlightGrid->boundsMinTileY = minTileY;
    highlightGrid->boundsWidthTiles = maxTileX - minTileX + 1;
    highlightGrid->boundsHeightTiles = maxTileY - minTileY + 1;
    gridByteCount = highlightGrid->widthTiles * highlightGrid->heightTiles;
    codeGrid = Mem_AllocFromHeap(6, gridByteCount >= 0 ? gridByteCount : -gridByteCount, 5, 1);
    MI_CpuFill8(codeGrid, 0, gridByteCount);
    highlightGrid->highlightCodeGrid = codeGrid;
}
