#include "types.h"

extern s32 Unit_ResolveSelector(s32);
extern void UnitActor_GetWorldPositionByUnit(s32, s16 *, s16 *, s16 *);
extern s32 FX_Sqrt(s32);
extern s32 Unit_GetDirection(s32);
extern void UnitActor_QueueAnimationByUnit(s32, s32, s32, s32, s32);
extern void UnitActor_QueuePositionMoveByUnit(s32, s32, s32, s32, s32);

s32 EventScript_QueueUnitPositionMove(s32 a, s32 f1, s32 f2, s32 n, s16 y0, s16 d, s32 last)
{
    s32 h;
    s16 lx, lu, ly;
    s16 x, y, r;
    h = Unit_ResolveSelector(a);
    if (h == 0) {
        return 0;
    }
    UnitActor_GetWorldPositionByUnit(h, &lx, &lu, &ly);
    if (f2 != 0) {
        x = n * 32 + 16;
        y = y0 * 32 + 16;
    } else {
        x = lx + n;
        y = ly + y0;
    }
    if (f1 == 0) {
        r = d;
    } else {
        s32 q = (x - lx) * (x - lx);
        q += (y - ly) * (y - ly);
        q = FX_Sqrt(q << 12);
        r = (q / 4096) / d;
    }
    UnitActor_QueueAnimationByUnit(h, 1, Unit_GetDirection(h), 2, 0);
    UnitActor_QueuePositionMoveByUnit(h, x, y, r, last);
    return h;
}
