#include "types.h"

extern u32 Unit_GetProperty(u32 a, u32 b);
extern u8 *SystemData_GetUnitEvaluationComparisonRow(u32 v);

s32 ClanPub_GetUnitEvaluationComparisonValue(u32 a)
{
    u32 r;
    u8 *p;
    s32 v;
    if (a == 0) {
        return 0;
    }
    r = Unit_GetProperty(a, 9);
    p = SystemData_GetUnitEvaluationComparisonRow(r >> 2);
    switch (r & 3) {
    case 0:
        v = p[0];
        break;
    case 1:
        v = p[1];
        break;
    case 2:
        v = p[2];
        break;
    default:
        v = p[3];
        break;
    }
    return v % 10 + 1;
}
