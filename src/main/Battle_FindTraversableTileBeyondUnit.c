#include "types.h"

extern s32 Unit_HaveDifferentUnitFlagsBit0(void *, void *);
extern void Map_GetTileDimensions(u8 *, u8 *);
extern u32 Unit_GetBattleSlotProperty(void *, s32);
extern u32 Map_GetMaskedTileFlags(s32, s32);
extern u32 Unit_FindAtTile(u32, u32);
extern s32 Unit_IsTileTraversable(void *, s32, s32);

#pragma opt_loop_invariants off
s32 Battle_FindTraversableTileBeyondUnit(void *anchorUnit, void *traversingUnit, u8 *tileXOut, u8 *tileYOut)
{
    u8 mapTileDimensions[2];
    s8 candidateTileYSigned;
    u8 candidateTileYByte;
    u8 anchorTileX;
    s32 columnOffset;
    s32 candidateTileColumn;
    s32 tileFlagMatchCount;
    s32 rowOffset;
    s32 firstScanTileY;
    s32 candidateTileRow;
    u8 anchorTileY;
    if (Unit_HaveDifferentUnitFlagsBit0(anchorUnit, traversingUnit) == 0) {
        return 0;
    }
    Map_GetTileDimensions(&mapTileDimensions[1], &mapTileDimensions[0]);
    anchorTileX = Unit_GetBattleSlotProperty(anchorUnit, 0x2e);
    anchorTileY = Unit_GetBattleSlotProperty(anchorUnit, 0x2f);
    firstScanTileY = (u8)(anchorTileY + 2);
    rowOffset = 0;
    goto cj;
bj:
    candidateTileRow = firstScanTileY + rowOffset;
    if (candidateTileRow > mapTileDimensions[0]) {
        goto done;
    }
    candidateTileYByte = candidateTileRow;
    candidateTileYSigned = candidateTileYByte;
    tileFlagMatchCount = 0;
    columnOffset = -1;
    goto ck;
bk:
    candidateTileColumn = anchorTileX - columnOffset;
    if (Map_GetMaskedTileFlags((u8)candidateTileColumn, candidateTileYByte) & 4) {
        tileFlagMatchCount++;
    }
    if (Unit_FindAtTile((u8)candidateTileColumn, candidateTileYByte) == 0) {
        if (Unit_IsTileTraversable(traversingUnit, (s8)(u8)candidateTileColumn, candidateTileYSigned) != 0) {
            *tileXOut = candidateTileColumn;
            *tileYOut = candidateTileRow;
            return 1;
        }
    }
    columnOffset++;
ck:
    if (columnOffset <= 1) goto bk;
    if (tileFlagMatchCount >= 3) goto done;
    rowOffset++;
cj:
    if (rowOffset < 0x20) goto bj;
done:
    return 0;
}
