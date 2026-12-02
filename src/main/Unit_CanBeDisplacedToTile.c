#include "types.h"
extern BOOL Unit_IsDisplacementBlocked(void *o);
extern s32 Unit_IsTileTraversable(void *unit, s32 x, s32 y);
extern void *Battle_FindUnitCoveringTile(u32 x, u32 y, s32 chk);
extern u32 Unit_GetBattleSlotProperty(void *unit, s32 k);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 firstWorldX, s16 firstWorldZ, s16 secondWorldX, s16 secondWorldZ, u32 movementProfile);
extern s32 Map_GetMovementSurfaceHeight(s16 x, s16 y, u32 movementProfile);

BOOL Unit_CanBeDisplacedToTile(void *unit, s32 originTileX, s32 originTileY, s32 destinationTileX, s32 destinationTileY)
{
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    u32 v;
    if (Unit_IsDisplacementBlocked(unit)) return 0;
    if (destinationTileX < 0 || destinationTileY < 0) return 0;
    if (Unit_IsTileTraversable(unit, destinationTileX, destinationTileY) == 0) return 0;
    {
        void *p = Battle_FindUnitCoveringTile((u8)destinationTileX, (u8)destinationTileY, 0);
        if (p != 0 && p != unit) return 0;
    }
    ax = originTileX * 32 + 0x10;
    ay = originTileY * 32 + 0x10;
    bx = destinationTileX * 32 + 0x10;
    by = destinationTileY * 32 + 0x10;
    v = Unit_GetBattleSlotProperty(unit, 0x45);
    if (Map_AreWorldPositionsSurfaceConnected(ax, ay, bx, by, v) == 1) return 1;
    return Map_GetMovementSurfaceHeight(ax, ay, v) >= Map_GetMovementSurfaceHeight(bx, by, v);
}
