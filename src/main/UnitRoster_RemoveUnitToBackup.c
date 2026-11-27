#include "types.h"

extern s32 UnitRoster_FindByProperty(s32, s32);
extern u8 *SaveData_GetUnitRosterBase(void);
extern s32 Unit_GetProperty(void *, s32);
extern void Unit_ClearEquipmentSlots(s32);
extern void MI_CpuCopy8(s32, void *, s32);
extern void Unit_ClearRecord(s32);

static inline BOOL zero6(s32 t)
{
    return Unit_GetProperty((void *)t, 6) == 0;
}

static inline BOOL bit8(s32 t, s32 m)
{
    return (Unit_GetProperty((void *)t, 8) & m) != 0;
}

static inline BOOL nz4(void *p)
{
    return Unit_GetProperty(p, 4) != 0;
}

#pragma opt_lifetimes off
void UnitRoster_RemoveUnitToBackup(s32 a)
{
    u8 *r4;
    s32 r5;
    r5 = UnitRoster_FindByProperty(4, a);
    r4 = SaveData_GetUnitRosterBase() + 0xaa0;
    if (zero6(r5)) return;
    if (bit8(r5, 8)) return;
    if (nz4(r4 + 0x1000)) return;
    Unit_ClearEquipmentSlots(r5);
    MI_CpuCopy8(r5, r4 + 0x1000, 0x11c);
    Unit_ClearRecord(r5);
}
