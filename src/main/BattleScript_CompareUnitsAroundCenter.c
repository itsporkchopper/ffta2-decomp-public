#include "types.h"
extern void UnitActor_GetRenderPositionByUnit(u32 unit, s16 *renderPositionOut);
extern s32 BattleScript_GetUnitSortQuadrant(s16 *projectedPosition);
s32 BattleScript_CompareUnitsAroundCenter(u32 *leftUnit, u32 *rightUnit)
{
    s16 leftPosition[3];
    s16 rightPosition[3];
    s32 leftQuadrant, rightQuadrant;
    UnitActor_GetRenderPositionByUnit(*leftUnit, leftPosition);
    UnitActor_GetRenderPositionByUnit(*rightUnit, rightPosition);
    leftQuadrant = BattleScript_GetUnitSortQuadrant(leftPosition);
    rightQuadrant = BattleScript_GetUnitSortQuadrant(rightPosition);
    if (leftQuadrant < rightQuadrant) return -1;
    if (leftQuadrant > rightQuadrant) return 1;
    if (leftQuadrant != 0 && leftQuadrant != 1) goto other;
    {
        if (leftPosition[0] < rightPosition[0]) return -1;
        if (leftPosition[0] > rightPosition[0]) return 1;
        if (leftPosition[1] < rightPosition[1]) return -1;
        if (leftPosition[1] > rightPosition[1]) return 1;
    }
    goto end;
other:
    {
        if (leftPosition[0] > rightPosition[0]) return -1;
        if (leftPosition[0] < rightPosition[0]) return 1;
        if (leftPosition[1] > rightPosition[1]) return -1;
        if (leftPosition[1] < rightPosition[1]) return 1;
    }
end:
    return 0;
}
