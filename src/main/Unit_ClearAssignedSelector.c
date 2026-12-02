#include "unit.h"

extern s32 Unit_ResolveSelector(u32);
extern s32 Unit_GetProperty(Unit *, s32);

static inline BOOL z6(Unit *unit) { return Unit_GetProperty(unit, 6) == 0; }

void Unit_ClearAssignedSelector(u32 assignedSelector)
{
    Unit *unit;
    if (assignedSelector < 0xc0) return;
    if (assignedSelector > 0xd1) return;
    unit = (Unit *)Unit_ResolveSelector(assignedSelector);
    if (!z6(unit)) {
        unit->assignedSelector = 0;
    }
}
