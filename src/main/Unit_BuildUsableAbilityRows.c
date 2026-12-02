#include "types.h"

typedef struct {
    u32 lo : 8;
    u32 mid : 8;
    u32 pad : 8;
    u32 b24 : 1;
    u32 b25 : 1;
    u32 pad26 : 6;
} AbilityListQueryView;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *unit, s32 k);
extern u16 Unit_BuildLoadoutAbilityRows(s32 n, void *out, void *unit, AbilityListQueryView *query);
extern s32 Unit_FilterUsableAbilityRows(s32 n, void *tmp, void *out, void *unit, u32 resourceBudget, AbilityListQueryView *unused);

s32 Unit_BuildUsableAbilityRows(s32 rowCapacity, u8 *out, void *unit)
{
    AbilityListQueryView query;
    u8 *scratchRows = 0;
    u32 resourceBudget;
    s32 half;
    s32 r;

    resourceBudget = (u16)Unit_GetProperty(unit, 0x1f);
    MI_CpuFill8(&query, 0, 4);
    query.b24 = 1;
    query.b25 = 1;
    query.mid = 3;
    if (out != 0) {
        MI_CpuFill8(out, 0, rowCapacity << 3);
        scratchRows = out + (rowCapacity / 2) * 8;
    }
    half = rowCapacity / 2;
    r = Unit_FilterUsableAbilityRows((s16)Unit_BuildLoadoutAbilityRows((s16)half, scratchRows, unit, &query), scratchRows, out, unit, resourceBudget, &query);
    if (scratchRows != 0) {
        MI_CpuFill8(scratchRows, 0, half << 3);
    }
    return r;
}
