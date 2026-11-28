#include "types.h"
typedef struct {
    u8 pad0[4]; u8 battleSlotIndexPlusOne; u8 pad5[5]; u16 unitFlags; u8 pad_c[0x28 - 0xc];
    u8 unitStateFlagStorage[0xc]; u16 currentPrimaryResource; u16 maximumPrimaryResource; u16 currentSecondaryResource;
} MarkedRosterUnitResetPrefixView;
extern MarkedRosterUnitResetPrefixView *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(MarkedRosterUnitResetPrefixView *unit, u32 propertyId);
extern void MI_CpuFill8(void *, u32, u32);
static inline BOOL z(MarkedRosterUnitResetPrefixView *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(MarkedRosterUnitResetPrefixView *unit, u32 propertyMask) {
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}
void Battle_ResetMarkedRosterUnitState(void) {
    MarkedRosterUnitResetPrefixView *rosterUnit = UnitRoster_GetArray();
    s32 rosterIndex = 0;
    goto cond;
body:
    if (z(rosterUnit)) goto next;
    if (!has(rosterUnit, 0x800)) goto next;
    rosterUnit->unitFlags &= ~0x800;
    rosterUnit->battleSlotIndexPlusOne = 0;
    rosterUnit->currentPrimaryResource = rosterUnit->maximumPrimaryResource;
    rosterUnit->currentSecondaryResource = 0;
    MI_CpuFill8(rosterUnit->unitStateFlagStorage, 0, 0xc);
next:
    rosterIndex++;
    rosterUnit = (MarkedRosterUnitResetPrefixView *)((u8 *)rosterUnit + 0x11c);
cond:
    if (rosterIndex < 0x18) goto body;
}
