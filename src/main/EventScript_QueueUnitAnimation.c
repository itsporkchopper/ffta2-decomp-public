#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void UnitActor_QueueAnimationWaitByUnit();
extern u32 Unit_GetDirection();
extern void UnitActor_QueueAnimationByUnit();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
u32 EventScript_QueueUnitAnimation(u32 a, u32 b, u32 c, s32 d, u8 e, s32 f)
{
    s32 v;
    if (!z6(a)) {
        v = d != 0 ? 4 : 0;
        if (e != 0) v |= 0x40;
        UnitActor_QueueAnimationWaitByUnit(a);
        if (c == 0x1f) c = Unit_GetDirection(a);
        UnitActor_QueueAnimationByUnit(a, b, c, v, 0);
        if ((v & 4) == 0 && f == 0) UnitActor_QueueAnimationWaitByUnit(a);
    }
    return a;
}
