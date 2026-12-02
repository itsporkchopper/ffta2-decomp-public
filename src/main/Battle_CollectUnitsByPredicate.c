#include "battle_slot.h"
extern BattleSlot *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(BattleSlot *battleSlot, u32 propertyId);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
static inline BOOL z(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u32 unit, u32 flagMask) {
    return (Unit_GetProperty(unit, 8) & flagMask) != 0;
}
#pragma opt_strength_reduction off
s32 Battle_CollectUnitsByPredicate(u32 *unitsOut, s32 max, BOOL (*pred)(u32)) {
    BattleSlot *battleSlot;
    u32 unit;
    s32 n;
    s32 i;
    s32 unitFlagsBits5And12Set;
    battleSlot = BattleSlot_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 0x20)) goto next;
    unitFlagsBits5And12Set = 0;
    if (has(unit, 0x20)) {
        if (has(unit, 0x1000)) unitFlagsBits5And12Set = 1;
    }
    if (unitFlagsBits5And12Set != 0) goto next;
    if (pred(unit) == 0) goto next;
    if (unitsOut != 0) unitsOut[n] = unit;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    battleSlot++;
cond:
    if (i < 0x12) goto body;
end:
    return n;
}
