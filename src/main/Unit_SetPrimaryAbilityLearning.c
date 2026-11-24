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
typedef struct { u32 pad[8]; u32 flag : 1; } AbilityRecordView;

extern s32 Unit_GetProperty(s32 o, s32 n);
extern AbilityListRowView *Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void Mem_Free(void *p);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern s32 Unit_BuildAbilityRows(s32 a, void *p, s32 o, AbilityListQueryView *w);
extern AbilityRecordView *AbilityData_GetRecord(s32 id);
extern void Unit_SetAbilityLearned(s32 a, s32 b, s32 c, s32 d, s32 e);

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
        AbilityRecordView *abilityRecord = AbilityData_GetRecord(id);
        if (abilityRecord->flag == 0 && b == 0) {
        } else {
            Unit_SetAbilityLearned(unit, 0xa, id, 0, learned);
        }
    }
    i++;
cond:
    if (i < n) goto body;
    Mem_Free(abilityRows);
}
