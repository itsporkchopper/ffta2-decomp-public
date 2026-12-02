#include "ability_data.h"

typedef struct {
    u32 abilityGroupId : 8;
    u32 b : 8;
    u32 c : 8;
    u32 d : 1;
    u32 e : 1;
    u32 rest : 6;
} AbilityListQueryView;

typedef struct { u16 id; u16 entryIndex; u32 y; } AbilityListRowView;

extern s32 Unit_GetProperty(s32 unit, s32 n);
extern AbilityListRowView *Mem_AllocFromHeap(s32 heapId, s32 size, s32 unusedParameter, s32 fromFront);
extern void Mem_Free(void *ptr);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Unit_BuildAbilityRows(s32 rowCapacity, void *outputRows, s32 unit, AbilityListQueryView *query);
extern void Unit_SetAbilityLearned(s32 unit, s32 b, s32 abilityId, s32 kind, s32 learned);

static inline BOOL z6(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }

void Unit_SetPrimaryAbilityLearning(s32 unit, s32 b, s32 learned)
{
    AbilityListRowView *abilityRows;
    AbilityListQueryView query;
    u16 i;
    u32 n;
    u16 id;

    if (z6(unit)) {
        return;
    }
    abilityRows = Mem_AllocFromHeap(8, 0x100, 2, 0);
    MI_CpuFill8(&query, 0, 4);
    query.d = 0;
    query.e = 0;
    query.b = 0;
    query.abilityGroupId = Unit_GetProperty(unit, 0xa);
    n = Unit_BuildAbilityRows(0x20, abilityRows, unit, &query);
    i = 0;
    goto cond;
body:
    id = abilityRows[i].id;
    if (id >= 1 && id <= 0x335) {
        AbilityDataRecord *abilityRecord = AbilityData_GetRecord(id);
        if (abilityRecord->flags.bits.flag00 == 0 && b == 0) {
        } else {
            Unit_SetAbilityLearned(unit, 0xa, id, 0, learned);
        }
    }
    i++;
cond:
    if (i < n) goto body;
    Mem_Free(abilityRows);
}
