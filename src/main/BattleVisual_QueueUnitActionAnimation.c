#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Unit_GetDirection(s32);
extern s32 Dir_FromDelta(s32, s32);

extern u32 UnitActor_GetRelativeDirectionAnimationFlags(s32, s32);
extern void UnitActor_QueueAnimationByUnit(s32, u16, s32, u32, s32);
extern void UnitActor_QueueSoundEffectByUnit(s32, s32, s32);
void BattleVisual_QueueUnitActionAnimation(s32 a, s32 b, s32 c, s32 d, u16 s0, s32 s1, s32 s2)
{
    u8 q[4];
    s32 x, y;
    u32 t;
    { s32 k = s0 < 0xff; if (k == 0) return; }
    Unit_GetTilePosition(b, &q[3], &q[2]);
    if (a != 0) {
        Unit_GetTilePosition(a, &q[1], &q[0]);
    } else {
        q[1] = q[3];
        q[0] = q[2];
    }
    x = (s8)(q[3] - q[1]);
    y = (s8)(q[2] - q[0]);
    if (c != 0) d = Unit_GetDirection(b);
    t = UnitActor_GetRelativeDirectionAnimationFlags(Dir_FromDelta(x, y), d);
    switch (s0 - 0x13) {
    case 0: case 1: case 3: case 4:
        break;
    default:
        t = 0;
    }
    if (s2 != 0) t = (u8)(t | 2);
    UnitActor_QueueAnimationByUnit(b, s0, d, t, 0);
    if (s1 != 0) UnitActor_QueueSoundEffectByUnit(b, 0x22, 0);
}
