#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
extern u32 *Battle_GetUnitTable(void);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_PassesObserverHiddenStateFilter(u32 observerUnit, u32 unit);
extern s32 Unit_GetFootprintTiles(u8 *tileCoordinatesOut, u32 unit, u32 anchorTileX, u8 anchorTileY);
static inline BOOL isz(u32 unit, u32 propertyId) { return Unit_GetProperty(unit, propertyId) == 0; }
static inline BOOL hasf(u32 unit, u32 propertyId, u32 flagMask) { return (Unit_GetProperty(unit, propertyId) & flagMask) != 0; }
u32 Battle_FindFilteredUnitAtFootprintTile(u32 footprintReferenceUnit, u32 tileX, u32 tileY, u32 anchorTileX, u8 referenceTileY)
{
    u8 footprintTiles[20];
    s32 i;
    s32 footprintTileCount;
    s32 j;
    u32 *unitTableCursor;
    unitTableCursor = Battle_GetUnitTable();
    i = 0;
    goto ocond;
obody:
    if (*unitTableCursor == 0) goto onext;
    if (isz(*unitTableCursor, 6)) goto onext;
    if (hasf(*unitTableCursor, 8, 0x20)) goto onext;
    if (Unit_PassesObserverHiddenStateFilter(footprintReferenceUnit, *unitTableCursor) == 0) goto onext;
    if (footprintReferenceUnit == *unitTableCursor) footprintTileCount = Unit_GetFootprintTiles(footprintTiles, *unitTableCursor, anchorTileX, *(volatile u8 *)&referenceTileY);
    else footprintTileCount = Unit_GetFootprintTiles(footprintTiles, *unitTableCursor, 0xff, 0xff);
    j = 0;
    goto icond;
ibody:
    if (tileX == footprintTiles[j * 2] && tileY == (footprintTiles + 1)[j * 2]) return *unitTableCursor;
    j++;
icond:
    if (j < footprintTileCount) goto ibody;
onext:
    i++;
    unitTableCursor++;
ocond:
    if (i < 0x12) goto obody;
    return 0;
}
