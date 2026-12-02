#include "unit.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(Unit *, s32);

static inline BOOL z6(Unit *unit) { return Unit_GetProperty(unit, 6) == 0; }

void Unit_AssignUnusedSelector(u32 assignedSelector, u32 unitSelector)
{
    Unit *unit;
    if (assignedSelector < 0xc0) return;
    if (assignedSelector > 0xd1) return;
    if (Unit_ResolveSelector(assignedSelector) != 0) return;
    if (unitSelector >= 0xc0 && unitSelector <= 0xd1) return;
    unit = (Unit *)Unit_ResolveSelector(unitSelector);
    if (Unit_GetProperty(unit, 3) != 0) return;
    if (!z6(unit)) {
        unit->assignedSelector = assignedSelector;
    }
}
