#include "unit.h"
extern Unit *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);
extern void MI_CpuFill8(void *, u32, u32);
static inline BOOL z(Unit *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(Unit *unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
void Battle_ResetMarkedRosterUnitState(void) {
    Unit *rosterUnit = UnitRoster_GetArray();
    s32 rosterIndex = 0;
    goto cond;
body:
    if (z(rosterUnit)) goto next;
    if (!has(rosterUnit, 0x800)) goto next;
    rosterUnit->flags &= ~0x800;
    rosterUnit->battleSlotNumber = 0;
    rosterUnit->currentPrimaryResource = rosterUnit->maximumPrimaryResource;
    rosterUnit->currentSecondaryResource = 0;
    MI_CpuFill8(rosterUnit->flagBits, 0, 0xc);
next:
    rosterIndex++;
    rosterUnit++;
cond:
    if (rosterIndex < 0x18) goto body;
}
