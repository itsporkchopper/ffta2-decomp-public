#include "save_data.h"

extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 Unit_GetProperty(void *, s32);
extern void *Unit_FindFreeRecord(s32);
extern void MI_CpuCopy8(const void *, void *, s32);
extern void Unit_AssignNumber(void *);
extern void Unit_ClearRecord(void *);

static inline BOOL zero6(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nz4(void *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

void UnitRoster_RestoreUnitFromBackup(void)
{
    u8 *backupUnit; void *freeUnit;
    backupUnit = SAVE_ROSTER_FIELD_ADDRESS(SaveData_GetUnitRosterBase(), backupUnit);
    if (zero6(backupUnit)) return;
    if (!nz4(backupUnit)) return;
    freeUnit = Unit_FindFreeRecord(0);
    MI_CpuCopy8(backupUnit, freeUnit, 0x11c);
    Unit_AssignNumber(freeUnit);
    Unit_ClearRecord(backupUnit);
}
