#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u32 abilityGroupId : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 1;
    u32 e : 1;
    u32 rest : 6;
} AbilityListQueryView;

typedef struct { u16 id; u16 entryIndex; u32 y; } AbilityListRowView;
typedef struct { u16 progressSum; u16 limitSum; } AbilityLearningTotals;

extern s32 Unit_GetProperty(s32 unit, s32 n);
extern AbilityListRowView *Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
extern void Mem_Free(void *ptr);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Unit_BuildAbilityRows(s32 rowCapacity, void *outputRows, s32 unit, AbilityListQueryView *query);
extern s32 Unit_HasResettableType(s32 unit);
extern u8 *Unit_GetAbilityProgressPointer(s32 unit, s32 abilityId, s32 x, s32 unitType, u32 *cnt, s32 z0, s32 z1);

static inline BOOL z6(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }

s32 Unit_SummarizeAbilityGroupLearning(s32 unit, s32 abilityGroupId, AbilityLearningTotals *out)
{
    AbilityListRowView *abilityRows;
    s32 hits;
    s32 flag;
    u16 i;
    u16 limitSum;
    u16 progressSum;
    AbilityListQueryView query;
    u32 rowCount;
    s32 cnt;
    s32 unitType;
    u8 *progressByte;
    s32 currentProgress;

    if (out != 0) {
        MI_CpuFill8(out, 0, 4);
    }
    if (z6(unit)) {
        return 0;
    }
    abilityRows = Mem_AllocFromHeap(8, 0x100, 2, 0);
    MI_CpuFill8(&query, 0, 4);
    query.d = 0;
    query.e = 0;
    query.b = 0;
    query.abilityGroupId = abilityGroupId;
    rowCount = Unit_BuildAbilityRows(0x20, abilityRows, unit, &query);
    limitSum = 0;
    progressSum = 0;
    hits = 0;
    flag = 0;
    if (Unit_HasResettableType(unit) != 0) {
        if (abilityGroupId == 0x2c) {
            flag = 1;
        }
    }
    unitType = (u8)Unit_GetProperty(unit, 6);
    i = 0;
    goto cond;
body:
    progressByte = Unit_GetAbilityProgressPointer(unit, abilityRows[i].id, abilityRows[i].entryIndex, unitType, &cnt, 0, 0);
    if (flag != 0) {
        progressSum = progressSum + cnt;
        limitSum = limitSum + cnt;
        if (progressByte != 0) {
            if (*progressByte & 0x80) {
                hits++;
            }
        }
    } else if (progressByte != 0) {
        currentProgress = *progressByte;
        if (currentProgress & 0x80) {
            hits++;
        }
        currentProgress = currentProgress & 0x7f;
        if (currentProgress > (s32)cnt) {
            currentProgress = cnt;
        }
        progressSum = progressSum + currentProgress;
        limitSum = limitSum + cnt;
    }
    i++;
cond:
    if (i < rowCount) goto body;
    Mem_Free(abilityRows);
    if (out != 0) {
        out->limitSum = limitSum;
        out->progressSum = progressSum;
    }
    return hits;
}
