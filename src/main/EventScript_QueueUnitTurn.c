#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 Unit_GetDirection();
extern void UnitActor_QueueAnimationByUnit();
extern u32 UnitActor_QueueTurnByUnit();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
u32 EventScript_QueueUnitTurn(u32 a, u32 b)
{
    u32 r = 1;
    if (b >= 0x1f) return 0;
    if (!z6(a)) {
        u32 h = Unit_GetDirection(a);
        if (b == h) return 0;
        UnitActor_QueueAnimationByUnit(a, 0, h, 2, 0);
        r = UnitActor_QueueTurnByUnit(a, b, 4);
    }
    if (r == 0) a = 0;
    return a;
}
