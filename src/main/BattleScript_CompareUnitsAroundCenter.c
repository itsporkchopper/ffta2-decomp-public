#include "types.h"
extern void UnitActor_GetRenderPositionByUnit(u32 a, s16 *b);
extern s32 BattleScript_GetUnitSortQuadrant(s16 *p);
s32 BattleScript_CompareUnitsAroundCenter(u32 *a, u32 *b)
{
    s16 pa[3];
    s16 pb[3];
    s32 qa, qb;
    UnitActor_GetRenderPositionByUnit(*a, pa);
    UnitActor_GetRenderPositionByUnit(*b, pb);
    qa = BattleScript_GetUnitSortQuadrant(pa);
    qb = BattleScript_GetUnitSortQuadrant(pb);
    if (qa < qb) return -1;
    if (qa > qb) return 1;
    if (qa != 0 && qa != 1) goto other;
    {
        if (pa[0] < pb[0]) return -1;
        if (pa[0] > pb[0]) return 1;
        if (pa[1] < pb[1]) return -1;
        if (pa[1] > pb[1]) return 1;
    }
    goto end;
other:
    {
        if (pa[0] > pb[0]) return -1;
        if (pa[0] < pb[0]) return 1;
        if (pa[1] > pb[1]) return -1;
        if (pa[1] < pb[1]) return 1;
    }
end:
    return 0;
}
