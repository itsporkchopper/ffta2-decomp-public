#include "unit.h"

extern u32 ItemData_IsWeapon(u32 itemId);

void Unit_ClearEquippedWeapons(Unit *unit)
{
    u32 i;
    i = 0;
    goto cond;
body:
    if (ItemData_IsWeapon(unit->equippedItemIds[i]) != 0) {
        unit->equippedItemIds[i] = 0;
    }
    i++;
cond:
    if (i < 5) goto body;
}
