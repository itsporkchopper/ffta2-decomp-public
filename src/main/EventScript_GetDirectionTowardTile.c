#include "types.h"
#pragma opt_lifetimes off
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDirection();
extern void UnitActor_GetWorldPositionByUnit();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
u32 EventScript_GetDirectionTowardTile(u32 a, s32 b, s32 c)
{
    u32 r;
    s16 x;
    s16 m;
    s16 y;
    s16 tx;
    s16 ty;
    s16 dx;
    s16 dy;
    s32 t;
    if (z6(a)) return 0;
    r = Unit_GetDirection(a);
    UnitActor_GetWorldPositionByUnit(a, &x, &m, &y);
    tx = b * 32 + 16;
    ty = c * 32 + 16;
    if (x == tx && y == ty) return r;
    t = x - tx;
    dx = t < 0 ? -t : t;
    t = y - ty;
    dy = t < 0 ? -t : t;
    if (x < tx) {
        r = 2;
        if (dy > dx) {
            if (y < ty) r = 0; else r = 3;
        }
        return r;
    } else if (x > tx) {
        r = 1;
        if (dy > dx) {
            if (y < ty) r = 0; else r = 3;
        }
        return r;
    } else if (y < ty) {
        r = 0;
        if (dx > dy) {
            if (x < tx) r = 2; else r = 1;
        }
        return r;
    } else if (y > ty) {
        r = 3;
        if (dx > dy) {
            if (x < tx) r = 2; else r = 1;
        }
        return r;
    }
    return r;
}
