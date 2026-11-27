#include "types.h"
extern BOOL Unit_IsDisplacementBlocked(void *o);
extern s32 Unit_IsTileTraversable(void *o, s32 x, s32 y);
extern void *Battle_FindUnitCoveringTile(u32 x, u32 y, s32 c);
extern u32 Unit_GetBattleSlotProperty(void *o, s32 k);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 a, s16 b, s16 c, s16 d, u32 e);
extern s32 Map_GetMovementSurfaceHeight(s16 a, s16 b, u32 c);

BOOL Unit_CanBeDisplacedToTile(void *o, s32 x0, s32 y0, s32 x1, s32 y1)
{
    s16 ax;
    s16 ay;
    s16 bx;
    s16 by;
    u32 v;
    if (Unit_IsDisplacementBlocked(o)) return 0;
    if (x1 < 0 || y1 < 0) return 0;
    if (Unit_IsTileTraversable(o, x1, y1) == 0) return 0;
    {
        void *p = Battle_FindUnitCoveringTile((u8)x1, (u8)y1, 0);
        if (p != 0 && p != o) return 0;
    }
    ax = x0 * 32 + 0x10;
    ay = y0 * 32 + 0x10;
    bx = x1 * 32 + 0x10;
    by = y1 * 32 + 0x10;
    v = Unit_GetBattleSlotProperty(o, 0x45);
    if (Map_AreWorldPositionsSurfaceConnected(ax, ay, bx, by, v) == 1) return 1;
    return Map_GetMovementSurfaceHeight(ax, ay, v) >= Map_GetMovementSurfaceHeight(bx, by, v);
}
