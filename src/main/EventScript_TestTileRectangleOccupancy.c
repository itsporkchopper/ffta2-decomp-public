#include "types.h"

extern s32 Unit_GetProperty(s32, s32);
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Battle_FindUnitAtTile(u32, u32);

static inline BOOL z6(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }

#pragma opt_lifetimes off
s32 EventScript_TestTileRectangleOccupancy(s32 unit, u32 x0, u32 y0, u32 x1, u32 y1)
{
    u8 unitTile[2];
    u32 x, y;
    s32 matchAnyUnit = 0;
    if (z6(unit)) {
        matchAnyUnit = 1;
    } else {
        Unit_GetTilePosition(unit, &unitTile[1], &unitTile[0]);
    }
    if (x0 > x1) {
        x = x0;
        x0 = x1;
        x1 = x;
    }
    if (y0 > y1) {
        y = y0;
        y0 = y1;
        y1 = y;
    }
    y = y0;
    goto cy;
by:
    x = x0;
    goto cx;
bx:
    if (matchAnyUnit != 0) {
        if (Battle_FindUnitAtTile(x, y) != 0) return 1;
    } else {
        if (x == unitTile[1] && y == unitTile[0]) return 1;
    }
    x = (x + 1) & 0xff;
cx:
    if (x <= x1) goto bx;
    y = (y + 1) & 0xff;
cy:
    if (y <= y1) goto by;
    return 0;
}
