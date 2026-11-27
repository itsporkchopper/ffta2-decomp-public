#include "types.h"
typedef struct { u8 p[0xc]; void (*f)(u32); } O;
extern u32 Unit_GetDirection(u32 a);
extern void UnitActor_QueueAnimationByUnit(u32 a, u32 b, u32 c, u32 d, u32 e);
extern u8 *Battle_GetContext(void);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *p, u32 a);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 EfxCommon_CreateSingleTargetInstance(u32 a);
extern s32 Efx_IsHandleFinished(u32 a);
void BattleVisual_RunUnitCommonEffectAnimationSequence(u32 a, O *o)
{
    u32 h;
    UnitActor_QueueAnimationByUnit(a, 2, Unit_GetDirection(a), 0, 0);
    goto c1;
l1: o->f(1);
c1: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, a) == 0) goto l1;
    o->f(0x10);
    h = EfxCommon_CreateSingleTargetInstance((u8)Unit_GetProperty(a, 2));
    UnitActor_QueueAnimationByUnit(a, 3, Unit_GetDirection(a), 0, 0);
    goto c2;
l2: o->f(1);
c2: if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, a) == 0) goto l2;
    o->f(6);
l3: o->f(1);
    if (Efx_IsHandleFinished(h) == 0) goto l3;
}
