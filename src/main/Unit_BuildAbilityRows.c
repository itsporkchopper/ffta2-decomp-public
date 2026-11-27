#include "types.h"

typedef struct {
    s32 abilityGroupId : 8;
    s32 pad : 16;
    s32 b24 : 1;
    s32 b25 : 1;
    s32 b26 : 1;
    s32 b27 : 1;
    s32 b28 : 1;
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

typedef struct {
    u16 firstEntryIndex;
    u16 lastEntryIndex;
} AbilityGroupBoundsView;

typedef struct {
    u16 abilityId;
    u8 pad[14];
} Ent;

typedef struct {
    u8 pad0[3];
    u8 baseCost;
    u8 pad4[4];
    u16 equipmentRequirement;
    u8 conditionCode;
    u8 pad11[0x15];
    u32 w0 : 9;
    u32 b9 : 1;
    u32 w1 : 12;
    u32 b22 : 1;
    u32 b23 : 1;
    u32 w2 : 3;
    u32 b27 : 1;
} AbilityRecordView;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern s32 Unit_BuildRAbilityRows(s32 n, AbilityListRowView *out, void *w, AbilityListQueryView *f);
extern s32 Unit_BuildPAbilityRows(s32 n, AbilityListRowView *out, void *w, AbilityListQueryView *f);
extern AbilityGroupBoundsView *AbilityGroup_GetData(s32);
extern Ent *AbilityEntry_GetData(s32 i);
extern AbilityRecordView *AbilityData_GetRecord(s32 id);
extern s32 Unit_TestAbilityRowInclusion(void *w, s32 id, s32 a, AbilityListQueryView *f, s32 *out);
extern s32 Unit_CheckAbilityEquipmentRequirement(void *w, u32 v, s32 a, s32 b);
extern s32 Unit_CheckAbilityCondition(void *w, s32 k, s32 a, s32 b);
extern s32 Unit_TestFlagSafe(void *w, u32 v);
extern u8 Unit_GetAbilityItemCount(void *w, u32 id, s32 a);
extern u32 Unit_CalculateAbilityCost(void *w, u32 id);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL c20(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

#pragma opt_common_subs off
s32 Unit_BuildAbilityRows(s16 rowCapacity, AbilityListRowView *out, void *unit, AbilityListQueryView *query)
{
    Ent *abilityEntry;
    AbilityRecordView *abilityRecord;
    u32 cnt;
    s32 i;
    s32 s25;
    s32 s24;
    AbilityGroupBoundsView *groupBounds;
    s32 b1c; u8 b14; s32 b10; s32 b0c;

    cnt = 0;
    if (rowCapacity <= 0) {
        return 0;
    }
    if (isz(unit) || c20(unit)) {
        return 0;
    }
    if (query->b26) {
        return Unit_BuildRAbilityRows(rowCapacity, out, unit, query);
    }
    if (query->b27) {
        return Unit_BuildPAbilityRows(rowCapacity, out, unit, query);
    }
    if (out != 0) {
        MI_CpuFill8(out, 0, rowCapacity << 3);
    }
    if (query->abilityGroupId == 0) {
        return 0;
    }
    groupBounds = AbilityGroup_GetData(query->abilityGroupId);
    s25 = query->b25;
    s24 = query->b24;
    i = groupBounds->firstEntryIndex;
    goto cond;
body:
    abilityEntry = AbilityEntry_GetData(i);
    if (cnt == rowCapacity) goto done;
    b1c = 0;
    if (Unit_TestAbilityRowInclusion(unit, abilityEntry->abilityId, i, query, &b1c) == 0) goto next;
    abilityRecord = AbilityData_GetRecord(abilityEntry->abilityId);
    if (abilityEntry->abilityId >= 1 && abilityEntry->abilityId <= 0x335) {
        if (Unit_CheckAbilityEquipmentRequirement(unit, abilityRecord->equipmentRequirement, s25, s24) == 0) {
            b1c = 1;
        }
        if (abilityRecord->conditionCode < 0xc) {
            if (Unit_CheckAbilityCondition(unit, abilityRecord->conditionCode, s24, s25) == 0) {
                b1c = 1;
            }
        }
        if (abilityRecord->b27 && s24 != 0 && s25 != 0) {
            if (Unit_TestFlagSafe(unit, 3) == 0) {
                b1c = 1;
            }
        }
    }
    b14 = 0;
    b10 = 0;
    b0c = 1;
    if (abilityRecord->conditionCode >= 0xc) {
        if (Unit_CheckAbilityCondition(unit, abilityRecord->conditionCode, s24, s25) == 0) {
            b1c = 1;
        }
    }
    if (abilityRecord->b22) {
        b10 = 1;
        b14 = Unit_GetAbilityItemCount(unit, abilityEntry->abilityId, s25);
        if (b14 == 0 && !abilityRecord->b23) goto next;
        b0c = 0;
    } else if (abilityRecord->baseCost != 0) {
        b14 = Unit_CalculateAbilityCost(unit, abilityEntry->abilityId) & 0xff;
        b10 = 1;
    }
    if (out != 0) {
        out[cnt].abilityId = abilityEntry->abilityId;
        out[cnt].entryIndex = i;
        out[cnt].costOrItemCount = b14;
        out[cnt].f0 = (abilityRecord->baseCost != 0);
        out[cnt].f2 = b10;
        out[cnt].f1 = abilityRecord->b9;
        out[cnt].f3 = (abilityRecord->equipmentRequirement == 0x87);
        out[cnt].f4 = b1c;
        out[cnt].f5 = b0c;
    }
    cnt = (u16)(cnt + 1);
next:
    i++;
cond:
    if (i <= groupBounds->lastEntryIndex) goto body;
done:
    return cnt;
}
