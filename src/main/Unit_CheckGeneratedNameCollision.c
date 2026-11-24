#include "types.h"

typedef struct {
    u8 p0[0xc];
    u16 nameMessageAndFlag;
} UnitNameView;

extern u32 Unit_GetProperty(UnitNameView *u, u32 n);

static inline BOOL z6(UnitNameView *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL nz4(UnitNameView *unit)
{
    return Unit_GetProperty(unit, 4) != 0;
}

static inline BOOL tm(UnitNameView *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

s32 Unit_CheckGeneratedNameCollision(UnitNameView *unit, UnitNameView *otherUnit)
{
    u32 nameMessageAndFlag;
    u32 r7;

    nameMessageAndFlag = unit->nameMessageAndFlag;
    if (z6(otherUnit)) goto fail;
    if (tm(otherUnit, 0x40)) goto fail;
    r7 = 0;
    if (tm(otherUnit, 0x20)) {
        if (tm(otherUnit, 0x1000)) r7 = 1;
    }
    if (r7) {
    fail:
        return -1;
    }
    if (otherUnit == unit) return -1;
    if (nz4(otherUnit)) return -1;
    if (otherUnit->nameMessageAndFlag & 0x8000) return -1;
    return nameMessageAndFlag == Unit_GetProperty(otherUnit, 9);
}
