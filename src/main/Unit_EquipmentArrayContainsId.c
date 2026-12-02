#include "unit.h"

u32 Unit_EquipmentArrayContainsId(Unit *unit, u32 itemId)
{
    u32 i;
    if (unit == 0) return 0;
    i = 0;
    goto cond;
body:
    if (itemId == unit->equippedItemIds[i]) return 1;
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
