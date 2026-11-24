#include "types.h"

extern void func_02059d14(void *o, u32 a, u32 b);
extern u32 UnitActor_IsAnimationLooping(u32 a);
extern u32 UnitActor_IsAnimationPaused(u32 a);
extern u32 UnitActor_GetAnimationId(u32 a);
extern u32 UnitActor_GetDirection(u32 a);
extern void UnitActor_QueueAnimation(void *o, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

void func_0205e060(void *o, u32 a)
{
    u32 f1, f2, r6;
    func_02059d14(o, a, 1);
    if (UnitActor_IsAnimationLooping(a) != 0) {
        f1 = 4;
    } else {
        f1 = 0;
    }
    if (UnitActor_IsAnimationPaused(a) != 0) {
        f2 = 2;
    } else {
        f2 = 0;
    }
    r6 = UnitActor_GetAnimationId(a);
    UnitActor_QueueAnimation(o, a, r6, UnitActor_GetDirection(a), (u8)(f2 | f1), 0, 0);
    func_02059d14(o, a, 0);
}
