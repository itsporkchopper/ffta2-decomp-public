#include "types.h"

extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 Unit_GetProperty(void *, s32);
extern void *Unit_FindFreeRecord(s32);
extern void MI_CpuCopy8(const void *, void *, s32);
extern void Unit_AssignNumber(void *);
extern void Unit_ClearRecord(void *);

static inline BOOL zero6(void *t)
{
    return Unit_GetProperty(t, 6) == 0;
}

static inline BOOL nz4(void *p)
{
    return Unit_GetProperty(p, 4) != 0;
}

void UnitRoster_RestoreUnitFromBackup(void)
{
    u8 *q; void *r5;
    q = SaveData_GetUnitRosterBase() + 0x1aa0;
    if (zero6(q)) return;
    if (!nz4(q)) return;
    r5 = Unit_FindFreeRecord(0);
    MI_CpuCopy8(q, r5, 0x11c);
    Unit_AssignNumber(r5);
    Unit_ClearRecord(q);
}
