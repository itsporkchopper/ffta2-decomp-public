#include "types.h"
extern void UnitActor_GetRenderPositionByUnit(s32 a, s16 *b);
extern s32 Unit_GetProperty(s32 a, s32 b);
extern void BattleVisual_QueueUnitIndicatorAtPosition(s32 a, s16 *b, s32 c);

void BattleVisual_QueueIndicatorAboveUnit(s32 a, s32 b)
{
    s16 v[4];
    UnitActor_GetRenderPositionByUnit(a, v);
    v[1] -= 0x20;
    if (b == 3) v[1] -= 0x20;
    BattleVisual_QueueUnitIndicatorAtPosition(b, v, (u8)Unit_GetProperty(a, 2));
}
