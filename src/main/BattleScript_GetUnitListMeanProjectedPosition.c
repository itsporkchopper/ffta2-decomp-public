#include "types.h"
typedef struct { s16 x, y; } Pt;
extern void UnitActor_GetRenderPositionByUnit(u32 a, Pt *out);
extern s32 _s32_div_f(s32 a, s32 b);
void BattleScript_GetUnitListMeanProjectedPosition(u32 *list, s32 n, s32 *ox, s32 *oy)
{
    Pt p[2];
    s32 rx, ry;
    s32 sx, sy, i;
    sy = 0;
    sx = sy;
    i = sy;
    goto c;
b:
    UnitActor_GetRenderPositionByUnit(list[i], &p[0]);
    i++;
    sx += p[0].x;
    sy += p[0].y;
c:
    if (i < n) goto b;
sx = sx / n;
    sy = sy / n;
    *ox = sx;
    *oy = sy;
}
