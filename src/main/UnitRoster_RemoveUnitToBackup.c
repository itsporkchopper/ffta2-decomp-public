#include "save_data.h"

extern s32 UnitRoster_FindByProperty(s32, s32);
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 Unit_GetProperty(void *, s32);
extern void Unit_ClearEquipmentSlots(s32);
extern void MI_CpuCopy8(s32, void *, s32);
extern void Unit_ClearRecord(s32);

static inline BOOL zero6(s32 unit)
{
    return Unit_GetProperty((void *)unit, 6) == 0;
}

static inline BOOL bit8(s32 unit, s32 bitMask)
{
    return (Unit_GetProperty((void *)unit, 8) & bitMask) != 0;
}

static inline BOOL nz4(void *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

#pragma opt_lifetimes off
void UnitRoster_RemoveUnitToBackup(s32 templateId)
{
    u8 *backupUnit;
    s32 unit;
    unit = UnitRoster_FindByProperty(4, templateId);
    backupUnit = SAVE_ROSTER_FIELD_ADDRESS(SaveData_GetUnitRosterBase(), backupUnit);
    if (zero6(unit)) return;
    if (bit8(unit, 8)) return;
    if (nz4(backupUnit)) return;
    Unit_ClearEquipmentSlots(unit);
    MI_CpuCopy8(unit, backupUnit, 0x11c);
    Unit_ClearRecord(unit);
}
