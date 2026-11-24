#include "types.h"
typedef struct { s16 x, y; } Pt;
extern void UnitActor_GetRenderPositionByUnit(u32 a, Pt *out);
extern s32 _s32_div_f(s32 a, s32 b);
void BattleScript_GetUnitListMeanProjectedPosition(u32 *units, s32 count, s32 *meanXOut, s32 *meanYOut)
{
    Pt projectedPosition[2];
    s32 rx, ry;
    s32 sx, sy, i;
    sy = 0;
    sx = sy;
    i = sy;
    goto c;
b:
    UnitActor_GetRenderPositionByUnit(units[i], &projectedPosition[0]);
    i++;
    sx += projectedPosition[0].x;
    sy += projectedPosition[0].y;
c:
    if (i < count) goto b;
sx = sx / count;
    sy = sy / count;
    *meanXOut = sx;
    *meanYOut = sy;
}
