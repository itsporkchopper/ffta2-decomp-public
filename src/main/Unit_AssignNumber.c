#include "unit.h"
#pragma opt_lifetimes off

extern u32 Unit_GetProperty(void *unit, u32 propertyId);
extern Unit *BattleSlot_GetProperty(void *battleSlot, u32 propertyId);
extern u8 *BattleSlot_GetArray(void);
extern Unit *UnitRoster_GetArray(void);

static inline BOOL z6(void *unit)
{
    return Unit_GetProperty(unit, 6) == 0;
}

static inline BOOL tm(void *unit, u32 flagMask)
{
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}

void Unit_AssignNumber(Unit *unit)
{
    Unit *otherUnit;
    s32 id;
    s32 i;
    u32 D;
    u32 found;
    u8 *p;

    if (tm(unit, 1)) {
        unit->assignedNumber = 0;
        id = 1;
        goto c1;
    b1:
        D = (u32)BattleSlot_GetArray();
        found = 0;
        i = 0;
        goto c2;
    b2:
        otherUnit = BattleSlot_GetProperty((u8 *)D, 0x4a);
        if (!z6(otherUnit)) {
            if (tm(otherUnit, 1)) {
                if (otherUnit->assignedNumber == id) {
                    found = 1;
                    goto e2;
                }
            }
        }
        i++;
        D += 0x48;
    c2:
        if (i < 0x12) goto b2;
    e2:
        if (found == 0) {
            unit->assignedNumber = id;
            return;
        }
        id++;
    c1:
        if (id < 0xc) goto b1;
        unit->assignedNumber = 0xc;
    } else {
        if (tm(unit, 4)) {
            unit->assignedNumber = 0;
            return;
        }
        unit->assignedNumber = 0;
        D = 1;
        goto c3;
    b3:
        found = 0;
        otherUnit = UnitRoster_GetArray();
        id = 0;
        goto c4;
    b4:
        if (!z6(otherUnit)) {
            if (otherUnit->assignedNumber == D) {
                found = 1;
                goto e4;
            }
        }
        id++;
        otherUnit++;
    c4:
        if (id < 0x18) goto b4;
    e4:
        if (found == 0) {
            unit->assignedNumber = D;
            return;
        }
        D = (u8)(D + 1);
    c3:
        if (D <= 0x18) goto b3;
    }
}
