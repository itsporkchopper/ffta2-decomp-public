#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u8 *BattleSlot_GetProperty(u8 *battleSlot, u32 propertyId);
extern u32 Unit_GetProperty(u8 *unit, u32 propertyId);
extern s32 Unit_TestFlagSafe(u8 *unit, u32 flagIndex);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u8 *unit, u32 propertyMask) {
    return (Unit_GetProperty(unit, 8) & propertyMask) != 0;
}
s32 Battle_CountUnitsByDataGroup(u32 unitDataGroupId, s32 applyAdditionalFlagFilter) {
    u8 *battleSlot;
    u8 *unit;
    s32 matchingUnitCount;
    s32 battleSlotIndex;
    s32 f;
    s32 g;
    battleSlot = BattleSlot_GetArray();
    matchingUnitCount = 0;
    battleSlotIndex = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 0x20)) goto next;
    if (Unit_TestFlagSafe(unit, 1) != 0) goto next;
    if (Unit_TestFlagSafe(unit, 2) != 0) goto next;
    if (has(unit, 0x100)) goto next;
    if (applyAdditionalFlagFilter != 0) {
        f = 0;
        g = 0;
        if (!has(unit, 1)) {
            if (!has(unit, 4)) g = 1;
        }
        if (g != 0) {
            if (!has(unit, 0x20)) f = 1;
        }
        if (f != 0) goto next;
        if (has(unit, 4)) goto next;
    }
    if (unitDataGroupId == (Unit_GetProperty(unit, 5) & 0xff)) matchingUnitCount++;
next:
    battleSlotIndex++;
    battleSlot += 0x48;
cond:
    if (battleSlotIndex < 0x12) goto body;
    return matchingUnitCount;
}
