#include "unit.h"

s32 Unit_CountEquippedItemCopies(Unit *unit, u32 itemId) {
    s32 i;
    s32 copyCount;
    i = copyCount = 0;
    goto cond;
body:
    if (itemId == unit->equippedItemIds[i]) copyCount++;
    i++;
cond:
    if (i < 5) goto body;
    return copyCount;
}
