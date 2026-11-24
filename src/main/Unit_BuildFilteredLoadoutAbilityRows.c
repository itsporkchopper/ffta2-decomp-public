#include "types.h"

typedef struct {
    u32 abilityGroupId : 8;
    u32 pad : 8;
    u32 mid : 8;
} AbilityListQueryView;

typedef struct {
    u16 abilityId;
    u16 entryIndex;
    u32 w4;
} AbilityListRowView;

typedef struct {
    u8 pad[0x20];
    u32 pad0 : 5;
    u32 b5 : 1;
    u32 pad1 : 2;
    u32 b8 : 1;
} AbilityRecordView;

extern void MI_CpuFill8(void *p, s32 v, u32 n);
extern u32 Unit_GetProperty(void *w, s32 k);
extern u16 Unit_BuildLoadoutAbilityRows(s32 n, void *out, void *w, AbilityListQueryView *f);
extern AbilityRecordView *AbilityData_GetRecord(s32 id);

static inline BOOL isz(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL c20(void *unit)
{
    return (Unit_GetProperty(unit, 8) & 0x20) != 0;
}

s32 Unit_BuildFilteredLoadoutAbilityRows(s32 rowCapacity, AbilityListRowView *out, void *unit, AbilityListQueryView *query)
{
    s32 j;
    s32 found;
    AbilityListRowView *scratchRows;
    s32 i;
    s32 total;
    s32 cnt;
    AbilityRecordView *abilityRecord;
    s32 half;

    scratchRows = 0;
    if (rowCapacity <= 0) {
        return 0;
    }
    if (out != 0) {
        MI_CpuFill8(out, 0, rowCapacity << 3);
        scratchRows = out + rowCapacity / 2;
    }
    if (isz(unit) || c20(unit)) {
        return 0;
    }
    half = rowCapacity / 2;
    total = Unit_BuildLoadoutAbilityRows((s16)half, scratchRows, unit, query);
    cnt = 0;
    i = 0;
    goto icond;
ibody:
    abilityRecord = AbilityData_GetRecord(scratchRows[(u32)i].abilityId);
    if (query->mid == 1) {
        if (!abilityRecord->b8) goto next;
        found = 0;
        j = 0;
        goto jcond;
    jbody:
        if (out[j].abilityId == scratchRows[i].abilityId) {
            found = 1;
            goto jdone;
        }
        j++;
    jcond:
        if (j < cnt) goto jbody;
    jdone:
        if (found != 0) goto next;
    } else if (query->mid == 0) {
        if (!abilityRecord->b5) goto next;
    }
    if (cnt == half) goto done;
    if (out != 0) {
        out[cnt] = scratchRows[i];
    }
    cnt = (u16)(cnt + 1);
next:
    i++;
icond:
    if (i < total) goto ibody;
done:
    if (scratchRows != 0) {
        MI_CpuFill8(scratchRows, 0, half << 3);
    }
    return cnt;
}
