#include "types.h"
#include "unit.h"

typedef struct {
    u32 abilityGroupId : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 1;
    u32 e : 1;
    u32 rest : 6;
} AbilityListQueryView;

extern u32 Unit_GetProperty(s32 unit, s32 n);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Unit_BuildAbilityRows(s16 n, void *outputRows, s32 unit, AbilityListQueryView *query);
extern s32 Unit_FilterUsableAbilityRows(s16 n, void *inputRows, void *out, s32 unit, s32 resourceBudget, AbilityListQueryView *unused);

static inline BOOL t1(s32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0; }
static inline BOOL t4(s32 unit) { return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0; }

s32 Unit_BuildUsableItemAbilityRows(s32 rowCapacity, void *abilityRows, s32 unit)
{
    void *scratchRows = 0;
    AbilityListQueryView query;
    s32 r;
    u16 resourceBudget = Unit_GetProperty(unit, 0x1f);
    s32 ok = 1;
    s32 halfCapacity;

    if (!t1(unit)) {
        if (!t4(unit)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        return 0;
    }
    if (abilityRows != 0) {
        MI_CpuFill8(abilityRows, 0, rowCapacity * 8);
        scratchRows = (u8 *)abilityRows + (rowCapacity / 2) * 8;
    }
    MI_CpuFill8(&query, 0, 4);
    query.e = 1;
    query.d = 1;
    query.b = 3;
    query.c = 1;
    query.abilityGroupId = 0x57;
    halfCapacity = rowCapacity / 2;
    r = Unit_FilterUsableAbilityRows(Unit_BuildAbilityRows(halfCapacity, scratchRows, unit, &query), scratchRows, abilityRows, unit, resourceBudget, &query);
    if (scratchRows != 0) {
        MI_CpuFill8(scratchRows, 0, halfCapacity * 8);
    }
    return r;
}
