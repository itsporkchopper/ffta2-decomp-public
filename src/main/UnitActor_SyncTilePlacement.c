#include "types.h"
typedef struct { u8 a; u8 b; u8 pad[2]; u32 flags; u8 c; } TilePlacementAccess;
extern u32 Unit_GetBattleSlotProperty(void *o, s32 k);
extern s32 Map_GetTileInfo(TilePlacementAccess *w, u32 x, u32 y);
extern void Map_TileToWorldPosition(s16 *a, s16 *b, s16 *c, u32 x, u32 bb, u32 y);
extern s32 Unit_UsesMovementModeTwo(void *o);
extern s32 Map_IsTexturePaletteReloadPending(void);
extern s32 UnitActor_IsBelowFlaggedTileSurface(void *o);
extern void *UnitActor_GetUnit(void *o);
extern s32 Unit_TestFlag(void *o, s32 k);

void UnitActor_SyncTilePlacement(u8 *actor)
{
    TilePlacementAccess tile;
    u32 x = (u8)Unit_GetBattleSlotProperty(*(void **)(actor + 0xc), 0x2e);
    u32 y = (u8)Unit_GetBattleSlotProperty(*(void **)(actor + 0xc), 0x2f);
    if (Map_GetTileInfo(&tile, x, y) != 0) {
        Map_TileToWorldPosition((s16 *)(actor + 0x30), (s16 *)(actor + 0x32), (s16 *)(actor + 0x34), x, tile.b, y);
        if (tile.flags & 0x40) {
            *(s16 *)(actor + 0x32) = *(s16 *)(actor + 0x32) - ((tile.c << 4) >> 1);
        }
        if (tile.flags & 0x2) {
            if (Unit_UsesMovementModeTwo(*(void **)(actor + 0xc)) != 0) {
                *(s16 *)(actor + 0x32) = *(s16 *)(actor + 0x32) - 0x10;
            }
        }
    }
    if (Map_IsTexturePaletteReloadPending() == 0) {
        if (UnitActor_IsBelowFlaggedTileSurface(actor) != 0) {
            *(u16 *)(actor + 0xda) |= 4;
        } else {
            *(u16 *)(actor + 0xda) &= ~4;
        }
    }
    if (Unit_TestFlag(UnitActor_GetUnit(actor), 0xb) != 0) {
        *(u16 *)(actor + 0xda) |= 0x100;
    }
}
