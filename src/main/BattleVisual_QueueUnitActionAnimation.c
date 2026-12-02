#include "types.h"
#pragma opt_propagation off
#pragma opt_common_subs off
extern void Unit_GetTilePosition(s32, u8 *, u8 *);
extern s32 Unit_GetDirection(s32);
extern s32 Dir_FromDelta(s32, s32);

extern u32 UnitActor_GetRelativeDirectionAnimationFlags(s32, s32);
extern void UnitActor_QueueAnimationByUnit(s32, u16, s32, u32, s32);
extern void UnitActor_QueueSoundEffectByUnit(s32, s32, s32);
void BattleVisual_QueueUnitActionAnimation(s32 referenceUnit, s32 unit, s32 renderSourceUnit, s32 facing, u16 animationId, s32 s1, s32 s2)
{
    u8 q[4];
    s32 x, y;
    u32 t;
    { s32 k = animationId < 0xff; if (k == 0) return; }
    Unit_GetTilePosition(unit, &q[3], &q[2]);
    if (referenceUnit != 0) {
        Unit_GetTilePosition(referenceUnit, &q[1], &q[0]);
    } else {
        q[1] = q[3];
        q[0] = q[2];
    }
    x = (s8)(q[3] - q[1]);
    y = (s8)(q[2] - q[0]);
    if (renderSourceUnit != 0) facing = Unit_GetDirection(unit);
    t = UnitActor_GetRelativeDirectionAnimationFlags(Dir_FromDelta(x, y), facing);
    switch (animationId - 0x13) {
    case 0: case 1: case 3: case 4:
        break;
    default:
        t = 0;
    }
    if (s2 != 0) t = (u8)(t | 2);
    UnitActor_QueueAnimationByUnit(unit, animationId, facing, t, 0);
    if (s1 != 0) UnitActor_QueueSoundEffectByUnit(unit, 0x22, 0);
}
