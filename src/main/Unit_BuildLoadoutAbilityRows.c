#include "types.h"
#include "unit.h"

typedef struct {
    s32 abilityGroupId : 8;
    s32 pad : 16;
    s32 b24 : 1;
    s32 b25 : 1;
} AbilityListQueryView;

typedef struct {
    u16 abilityId;
    u16 entryIndex;
    u8 costOrItemCount : 8;
    u8 f0 : 1;
    u8 f1 : 1;
    u8 f2 : 1;
    u8 f3 : 1;
    u8 f4 : 1;
    u8 f5 : 1;
    u8 pad5 : 2;
    u8 pad6[2];
} AbilityListRowView;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *unit, s32 k);
extern s32 Unit_TestFlagSafe(void *unit, u32 flagIndex);
extern s32 Unit_GetDataProperty(void *unit, s32 k);
extern s32 Unit_HasResettableType(void *unit);
extern s32 Unit_HasFixedLoadoutAbilityGroup(void *w);
extern s32 Unit_BuildAbilityRows(s32 n, AbilityListRowView *out, void *unit, AbilityListQueryView *query);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL c20(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

static inline BOOL c1(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_ENEMY_SIDE) != 0;
}

static inline BOOL c4(void *unit)
{
    return (Unit_GetProperty(unit, 8) & UNIT_FLAG_GUEST) != 0;
}

#pragma opt_propagation off
u16 Unit_BuildLoadoutAbilityRows(s32 rowCapacity, AbilityListRowView *abilityRows, void *unit, AbilityListQueryView *query)
{
    s32 v;
    s16 rowCount = 0;
    s32 ok;
    s32 abilityGroupId;

    if (rowCapacity <= 0) {
        return 0;
    }
    if (abilityRows != 0) {
        MI_CpuFill8(abilityRows, 0, rowCapacity << 3);
    }
    if (isz(unit) || c20(unit)) {
        return 0;
    }
    v = Unit_TestFlagSafe(unit, 0xa);
    ok = 1;
    if (!c1(unit)) {
        if (!c4(unit)) {
            ok = 0;
        }
    }
    if (ok == 0) {
        ok = query->b25;
    }
    if (Unit_GetDataProperty(unit, 0x8f) != 0) {
        ok = 0;
        v = ok;
    }
    if (ok != 0 || v != 0) {
        if (query->b24) {
            if (Unit_TestFlagSafe(unit, 0xb) == 0 && Unit_TestFlagSafe(unit, 0x20) == 0) {
                abilityRows->abilityId = 0x31f;
                abilityRows->entryIndex = 0;
                abilityRows->f1 = 1;
                rowCount = rowCount + 1;
                if (v != 0 && query->b24) {
                    return rowCount;
                }
            }
        }
    }
    abilityGroupId = Unit_GetProperty(unit, 0xa);
    if (abilityGroupId != 0) {
        query->abilityGroupId = abilityGroupId;
        rowCount = rowCount + (s16)Unit_BuildAbilityRows((s16)(rowCapacity - rowCount), abilityRows + rowCount, unit, query);
    }
    abilityGroupId = Unit_GetProperty(unit, 0xb);
    if (abilityGroupId != 0) {
        if (query->b24 == 0 || Unit_HasResettableType(unit) == 0) {
            query->abilityGroupId = abilityGroupId;
            rowCount = rowCount + (s16)Unit_BuildAbilityRows((s16)(rowCapacity - rowCount), abilityRows + rowCount, unit, query);
        }
    }
    if (Unit_HasFixedLoadoutAbilityGroup(unit) != 0) {
        query->abilityGroupId = 0x56;
        rowCount = rowCount + (s16)Unit_BuildAbilityRows((s16)(rowCapacity - rowCount), abilityRows + rowCount, unit, query);
    }
    return rowCount;
}
