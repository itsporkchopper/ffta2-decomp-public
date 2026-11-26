#include "types.h"

typedef struct E12 { u32 v; u32 b; u32 c; } E12;
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 _u32_div_f(u32 a, u32 b);

#pragma opt_strength_reduction off
u8 ClanPub_CalculateAverageSlotGrowthStage(E12 *a)
{
    u32 sum;
    u8 n;
    s32 i;
    i = sum = n = 0;
    goto cond;
body:
    if (a[i].v != 0) {
        sum += Unit_GetProperty(a[i].v, 0xe);
        n++;
    }
    i++;
cond:
    if (i < 6) goto body;
    return _u32_div_f(sum, n);
}
#pragma opt_strength_reduction reset
