#pragma opt_loop_invariants off
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#include "unit.h"
typedef struct { u32 f0; u16 abilityId, h6; u8 hasProgressPointer, b9, b10, packedProgress; } ItemAbilityLearningRowView;
extern u32 Unit_GetProperty(Unit *, u32);
extern s32 ItemAbility_BuildLearningRows(Unit *, u32, u32, ItemAbilityLearningRowView *);
u32 Unit_GetEquipmentSlotAbilityLossMask(Unit *unit, u8 slotIndex)
{
    s32 k;
    u32 idx;
    ItemAbilityLearningRowView learningRows[3];
    u32 abilityLossMask = 0;
    u32 abilityId;
    s32 rowCount;
    s32 j;
    u32 itemId;
    if (unit == 0) return abilityLossMask;
    if (slotIndex >= 5) return abilityLossMask;
    itemId = unit->equippedItemIds[slotIndex];
    if (itemId < 1 || itemId > 0x19b) return 0;
    rowCount = ItemAbility_BuildLearningRows(unit, itemId, 3, learningRows);
    j = abilityLossMask;
    goto c1;
b1:
    if (learningRows[j].hasProgressPointer == 0) goto n1;
    abilityId = learningRows[j].abilityId;
    if (abilityId >= 1 && abilityId <= 0x335) goto n1;
    if (learningRows[j].packedProgress & 0x80) goto n1;
    if (abilityId >= 0x336 && abilityId <= 0x352) {
        if (abilityId == (u16)Unit_GetProperty(unit, 0x28)) abilityLossMask |= 1;
    } else if (abilityId >= 0x353 && abilityId <= 0x37a) {
        if (abilityId == (u16)Unit_GetProperty(unit, 0x29)) abilityLossMask |= 2;
    }
n1:
    j++;
c1:
    if (j < rowCount) goto b1;
    j = 0;
    goto c2;
b2:
    if (j == slotIndex) goto n2;
    itemId = unit->equippedItemIds[j];
    if (itemId < 1 || itemId > 0x19b) goto n2;
    rowCount = ItemAbility_BuildLearningRows(unit, itemId, 3, learningRows);
    k = 0;
    goto c3;
b3:
    if (learningRows[k].hasProgressPointer == 0) goto n3;
    abilityId = learningRows[k].abilityId;
    if (abilityId >= 1 && abilityId <= 0x335) goto n3;
    if (abilityId >= 0x336 && abilityId <= 0x352) {
        if (abilityId == (u16)Unit_GetProperty(unit, 0x28)) abilityLossMask &= ~1;
    } else if (abilityId >= 0x353 && abilityId <= 0x37a) {
        if (abilityId == (u16)Unit_GetProperty(unit, 0x29)) abilityLossMask &= ~2;
    }
n3:
    k++;
c3:
    if (k < rowCount) goto b3;
n2:
    j++;
c2:
    if (j < 5) goto b2;
    return abilityLossMask;
}
