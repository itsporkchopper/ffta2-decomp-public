#include "map_tile_info.h"
#include "types.h"
#include "unit_actor.h"
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 propertyId);
extern void Map_TileToWorldPosition(s16 *worldXOut, s16 *worldHeightOut, s16 *worldZOut, u32 tileX, u32 tileHeight, u32 tileY);
extern s32 Unit_UsesMovementModeTwo(void *unit);
extern s32 Map_IsTexturePaletteReloadPending(void);
extern s32 UnitActor_IsBelowFlaggedTileSurface(void *actor);
extern void *UnitActor_GetUnit(void *actor);
extern s32 Unit_TestFlag(void *unit, s32 flagIndex);

void UnitActor_SyncTilePlacement(UnitActor *actor)
{
    MapTileInfoView tile;
    u32 tileX = (u8)Unit_GetBattleSlotProperty((void *)actor->unit, 0x2e);
    u32 tileY = (u8)Unit_GetBattleSlotProperty((void *)actor->unit, 0x2f);
    if (Map_GetTileInfo(&tile, tileX, tileY) != 0) {
        Map_TileToWorldPosition(&actor->worldX, &actor->worldHeight, &actor->worldZ, tileX, tile.tileHeight, tileY);
        if (tile.tileFlags & 0x40) {
            actor->worldHeight = actor->worldHeight - ((tile.slopeCodes[0] << 4) >> 1);
        }
        if (tile.tileFlags & 0x2) {
            if (Unit_UsesMovementModeTwo((void *)actor->unit) != 0) {
                actor->worldHeight = actor->worldHeight - 0x10;
            }
        }
    }
    if (Map_IsTexturePaletteReloadPending() == 0) {
        if (UnitActor_IsBelowFlaggedTileSurface(actor) != 0) {
            actor->flags |= 4;
        } else {
            actor->flags &= ~4;
        }
    }
    if (Unit_TestFlag(UnitActor_GetUnit(actor), 0xb) != 0) {
        actor->flags |= 0x100;
    }
}
