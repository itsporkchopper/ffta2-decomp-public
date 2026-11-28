#include "types.h"
typedef struct { u8 valid; u8 pad[3]; u32 flags; u32 w8; } TileSearchTileInfoView;
typedef struct { u8 traversalMode; u8 movementMode; } TileSearchMovementProfilePrefixView;
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_FindUnitAtTile(void *, u8, u8);
extern s32 Unit_UsesThreeByThreeFootprint();
extern s32 Unit_GetProperty();
extern s32 Unit_IsStateFlagOneClear();
extern s32 Map_GetTileHeightForMovementProfile();
extern s32 abs();
extern s32 Battle_IsTileSearchHeightStepAllowed();
extern s32 Map_GetTileSurfaceConnectionFlags();
extern s32 Battle_GetTileSearchDropLimit();
extern void Map_GetTileInfo(void *, u8, u8);
static inline BOOL is2(TileSearchMovementProfilePrefixView *movementProfile) { return ((volatile TileSearchMovementProfilePrefixView *)movementProfile)->movementMode == 2; }
static inline BOOL bit(void *unit, s32 propertyMask) { return (Unit_GetProperty(unit, 8) & propertyMask) != 0; }
BOOL Battle_CanTraverseTileSearchStep(TileSearchTileInfoView *destinationTileInfo, TileSearchTileInfoView *sourceTileInfo, s32 c, s32 sourceTileY, s32 destinationTileX, s32 destinationTileY, TileSearchMovementProfilePrefixView *movementProfile, u32 fl)
{
    s32 dx, dy;
    s32 destinationHeight, sourceHeight, sm, k, mx, my, surfaceConnectionFlags;
    s32 h;
    s32 midpointOccupyingUnit;
    s32 q1, q2;
    TileSearchTileInfoView midpointTileInfo;
    if (destinationTileInfo->valid == 0) return 0;
    switch (movementProfile->traversalMode) {
    case 0:
    case 1:
        if (destinationTileInfo->flags & 0x2000000d) return 0;
        if (destinationTileInfo->flags & 0x10) {
            if (movementProfile->movementMode != 4 && movementProfile->movementMode != 3) return 0;
        }
        if (destinationTileInfo->flags & 0x200) {
            if (movementProfile->movementMode != 4) return 0;
        }
        h = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, destinationTileX, destinationTileY);
        if (h != 0) {
            if (Unit_UsesThreeByThreeFootprint() != 0) return 0;
            if (bit(h, 0x20)) return 0;
            q1 = bit(h, 1) ? 1 : 0;
            q2 = (fl & 2) ? 1 : 0;
            if (q2 != q1) {
                if (Unit_IsStateFlagOneClear(h) != 0) return 0;
            }
        }
        dx = destinationTileX - c;
        dy = destinationTileY - sourceTileY;
        destinationHeight = Map_GetTileHeightForMovementProfile(movementProfile, destinationTileInfo);
        sourceHeight = Map_GetTileHeightForMovementProfile(movementProfile, sourceTileInfo);
        if (abs(dx) <= 1 && abs(dy) <= 1) {
            if (Battle_IsTileSearchHeightStepAllowed(movementProfile, sourceHeight, destinationHeight) != 0) goto one;
            surfaceConnectionFlags = Map_GetTileSurfaceConnectionFlags(destinationTileInfo, sourceTileInfo, (s8)dx, (s8)dy);
            if ((surfaceConnectionFlags & ~0xc000) == 0) return 0;
            if (!is2(movementProfile)) goto one;
            q1 = (surfaceConnectionFlags & ~0x8000) != 0 ? 1 : 0;
            q2 = (surfaceConnectionFlags & ~0x4000) != 0 ? 1 : 0;
            if (q2 == q1) goto one;
            return 0;
        }
        if ((u32)destinationHeight > (u32)sourceHeight) return 0;
        k = Battle_GetTileSearchDropLimit(movementProfile) << 4;
        if ((u32)k < (u32)abs(sourceHeight - destinationHeight)) return 0;
        c += dx >> 1;
        k = sourceTileY + (dy >> 1);
        Map_GetTileInfo(&midpointTileInfo, c, k);
        if (midpointTileInfo.valid == 0) return 0;
        if (midpointTileInfo.flags & 8) return 0;
        h = Map_GetTileHeightForMovementProfile(movementProfile, &midpointTileInfo);
        if ((u32)h > (u32)sourceHeight) return 0;
        midpointOccupyingUnit = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, c, k);
        if (midpointOccupyingUnit != 0) {
            if (Unit_UsesThreeByThreeFootprint() != 0) return 0;
            q1 = bit(midpointOccupyingUnit, 1) ? 1 : 0;
            q2 = (fl & 2) ? 1 : 0;
            if (q2 != q1) goto c08;
            if (!bit(midpointOccupyingUnit, 0x20)) goto one;
c08:
            if ((u32)(h + 0x40) > (u32)sourceHeight) return 0;
        }
one:
        return 1;
    case 2:
        if (destinationTileInfo->flags & 8) return 0;
        h = UnitActor_FindUnitAtTile(Battle_GetContext() + 0x1b8 + 0x9c00, destinationTileX, destinationTileY);
        if (h != 0) {
            if (Unit_UsesThreeByThreeFootprint() != 0) return 0;
        }
        return 1;
    case 3:
        return 1;
    default:
        return 0;
    }
}
