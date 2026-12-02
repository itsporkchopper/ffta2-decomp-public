#include "battle_context.h"
typedef struct {
    u32 unit;
    u8 centerTileX;
    u8 centerTileY;
    s16 centerTileHeight;
    u8 range;
    u8 mapObjectPlacementTargeting : 1;
    u8 includeFootprintTiles : 1;
    u8 mapWidthTiles;
    u8 mapHeightTiles;
    s32 heightDifferenceLimit;
} DiamondTileFilter;
extern s32 abs(s32 x);
extern s32 Map_GetTileInfo(void *tileInfoOut, u8 tileX, u8 tileY);
extern s32 Map_GetTileInfoSurfaceHeight(void *tileInfo);
extern BOOL Battle_IsTileInfoAllowedForCollection(void *tileInfo);
extern BOOL Battle_IsTileInfoAllowedForMapObjectPlacement(void *tileInfo);
extern s32 Unit_FootprintContainsTile(u32 unit, u8 originX, u8 originY, u8 tileX, u8 tileY);
extern BattleContext *Battle_GetContext(void);
extern void *UnitActorManager_FindActorCoveringTile(UnitActorManager *manager, u32 tileX, u32 tileY);
extern u32 UnitActor_GetUnit(UnitActor *actor);
BOOL Battle_IsDiamondTileCandidateAllowed(DiamondTileFilter *filter, s32 x, s32 y) {
    u8 tileInfo[12];
    s32 distanceX = abs(x - filter->centerTileX);
    s32 distanceY = abs(y - filter->centerTileY);
    if (distanceX + distanceY > filter->range) return 0;
    if (x < 0 || y < 0 || x >= filter->mapWidthTiles || y >= filter->mapHeightTiles) return 0;
    if (Map_GetTileInfo(tileInfo, (u8)x, (u8)y) == 0) return 0;
    if (abs(Map_GetTileInfoSurfaceHeight(tileInfo) - filter->centerTileHeight) > filter->heightDifferenceLimit) return 0;
    if (Battle_IsTileInfoAllowedForCollection(tileInfo) == 0) return 0;
    if (filter->includeFootprintTiles == 0) {
        if (Unit_FootprintContainsTile(filter->unit, filter->centerTileX, filter->centerTileY, (u8)x, (u8)y) != 0) return 0;
    }
    if (filter->mapObjectPlacementTargeting != 0) {
        UnitActor *coveringActor;
        if (Battle_IsTileInfoAllowedForMapObjectPlacement(tileInfo) == 0) return 0;
        coveringActor = UnitActorManager_FindActorCoveringTile(&Battle_GetContext()->actorManager, (u8)x, (u8)y);
        if (coveringActor != 0) {
            u32 unit = UnitActor_GetUnit(coveringActor);
            if (unit != filter->unit) return 0;
        }
    }
    return 1;
}
