#include "types.h"
typedef struct { u8 pad[0xa]; u16 h : 1; u16 selectionPreferenceMarked : 1; } RosterSelectionPreferencePrefixView;
extern RosterSelectionPreferencePrefixView *UnitRoster_GetArray(void);
extern u32 Unit_GetProperty(RosterSelectionPreferencePrefixView *unit, u32 propertyId);
static inline BOOL z(RosterSelectionPreferencePrefixView *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(RosterSelectionPreferencePrefixView *unit, u32 propertyMask) {
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}
void UnitRoster_ClearSelectionPreferenceMarks(void) {
    RosterSelectionPreferencePrefixView *rosterUnit = UnitRoster_GetArray();
    s32 rosterIndex = 0;
    goto cond;
body:
    if (z(rosterUnit)) goto next;
    if (!has(rosterUnit, 0x200)) rosterUnit->selectionPreferenceMarked = 0;
next:
    rosterIndex++;
    rosterUnit = (RosterSelectionPreferencePrefixView *)((u8 *)rosterUnit + 0x11c);
cond:
    if (rosterIndex < 0x18) goto body;
}
