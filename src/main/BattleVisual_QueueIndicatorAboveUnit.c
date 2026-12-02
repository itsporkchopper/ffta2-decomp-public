#include "types.h"
extern void UnitActor_GetRenderPositionByUnit(s32 unit, s16 *renderPositionOut);
extern s32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void BattleVisual_QueueUnitIndicatorAtPosition(s32 indicatorKind, s16 *renderPosition, s32 unitSlotCode);

void BattleVisual_QueueIndicatorAboveUnit(s32 a, s32 b)
{
    s16 v[4];
    UnitActor_GetRenderPositionByUnit(a, v);
    v[1] -= 0x20;
    if (b == 3) v[1] -= 0x20;
    BattleVisual_QueueUnitIndicatorAtPosition(b, v, (u8)Unit_GetProperty(a, 2));
}
