#include "unit.h"

extern u32 Unit_GetProperty(Unit *unit, u32 propertyId);

static inline BOOL z6(Unit *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nz4(Unit *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

static inline BOOL tm(Unit *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

s32 Unit_CheckGeneratedNameCollision(Unit *unit, Unit *otherUnit)
{
    u32 nameMessageAndFlag;
    u32 unitFlagsBits5And12Set;

    nameMessageAndFlag = unit->nameMessageAndFlag;
    if (z6(otherUnit)) goto fail;
    if (tm(otherUnit, 0x40)) goto fail;
    unitFlagsBits5And12Set = 0;
    if (tm(otherUnit, 0x20)) {
        if (tm(otherUnit, 0x1000)) unitFlagsBits5And12Set = 1;
    }
    if (unitFlagsBits5And12Set) {
    fail:
        return -1;
    }
    if (otherUnit == unit) return -1;
    if (nz4(otherUnit)) return -1;
    if (otherUnit->nameMessageAndFlag & 0x8000) return -1;
    return nameMessageAndFlag == Unit_GetProperty(otherUnit, 9);
}
