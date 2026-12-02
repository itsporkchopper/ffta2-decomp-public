#include "types.h"
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern s32 Unit_UsesThreeByTwoFootprint(void *unit);
extern s32 Unit_UsesThreeByThreeFootprint(void *unit);
extern s32 Unit_IsNeukhiaCore(void *unit);
extern const s8 gUnitSixTileFootprintOffsets[];
extern const s8 gUnitNineTileFootprintOffsets[];
extern const s8 gUnitThreeTileFootprintOffsets[];

#pragma opt_strength_reduction off
s32 Unit_GetFootprintTiles(u8 *tileCoordinatesOut, void *unit, u32 anchorTileX, u32 anchorTileY)
{
    u32 sixTileOffsetIndex;
    const s8 *sixTileOffsets;
    u8 *sixTileOutputCursor;
    u32 nineTileOffsetIndex, threeTileOffsetIndex;
    const s8 *nineTileOffsets, *threeTileOffsets;
    u8 *nineTileOutputCursor, *threeTileOutputCursor;
    if (anchorTileX == 0xff) anchorTileX = (u8)Unit_GetBattleSlotProperty(unit, 0x2e);
    if (anchorTileY == 0xff) anchorTileY = (u8)Unit_GetBattleSlotProperty(unit, 0x2f);
    if (Unit_UsesThreeByTwoFootprint(unit) != 0) {
        if (tileCoordinatesOut != 0) {
            tileCoordinatesOut[0] = anchorTileX;
            tileCoordinatesOut[1] = anchorTileY;
            sixTileOutputCursor = tileCoordinatesOut + 2;
            sixTileOffsets = gUnitSixTileFootprintOffsets;
            sixTileOffsetIndex = 0;
            goto c5;
        b5:
            sixTileOutputCursor[0] = anchorTileX + sixTileOffsets[0];
            sixTileOutputCursor[1] = anchorTileY + sixTileOffsets[1];
            sixTileOffsets += 2;
            sixTileOutputCursor += 2;
            sixTileOffsetIndex++;
        c5:
            if (sixTileOffsetIndex < 5) goto b5;
        }
        return 6;
    }
    if (Unit_UsesThreeByThreeFootprint(unit) != 0) {
        if (tileCoordinatesOut != 0) {
            tileCoordinatesOut[0] = anchorTileX;
            tileCoordinatesOut[1] = anchorTileY;
            nineTileOutputCursor = tileCoordinatesOut + 2;
            nineTileOffsets = gUnitNineTileFootprintOffsets;
            nineTileOffsetIndex = 0;
            goto c8;
        b8:
            nineTileOutputCursor[0] = anchorTileX + nineTileOffsets[0];
            nineTileOutputCursor[1] = anchorTileY + nineTileOffsets[1];
            nineTileOffsets += 2;
            nineTileOutputCursor += 2;
            nineTileOffsetIndex++;
        c8:
            if (nineTileOffsetIndex < 8) goto b8;
        }
        return 9;
    }
    if (Unit_IsNeukhiaCore(unit) != 0) {
        if (tileCoordinatesOut != 0) {
            tileCoordinatesOut[0] = anchorTileX;
            tileCoordinatesOut[1] = anchorTileY;
            threeTileOutputCursor = tileCoordinatesOut + 2;
            threeTileOffsets = gUnitThreeTileFootprintOffsets;
            threeTileOffsetIndex = 0;
            goto c2;
        b2:
            threeTileOutputCursor[0] = anchorTileX + threeTileOffsets[0];
            threeTileOutputCursor[1] = anchorTileY + threeTileOffsets[1];
            threeTileOffsets += 2;
            threeTileOutputCursor += 2;
            threeTileOffsetIndex++;
        c2:
            if (threeTileOffsetIndex < 2) goto b2;
        }
        return 3;
    }
    if (tileCoordinatesOut != 0) {
        tileCoordinatesOut[0] = anchorTileX;
        tileCoordinatesOut[1] = anchorTileY;
    }
    return 1;
}
#pragma opt_strength_reduction reset
