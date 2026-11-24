#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u8 *BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u8 *unit, u32 m) {
    return (Unit_GetProperty(unit, 8) & m) != 0;
}
void Battle_RenumberUnits(void) {
    u8 *battleSlot = BattleSlot_GetArray();
    u8 *unit;
    s32 i;
    s32 nextAssignedNumber;
    nextAssignedNumber = 1;
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 1)) {
        unit[9] = nextAssignedNumber;
        nextAssignedNumber++;
        goto next;
    }
    if (has(unit, 4)) unit[9] = 0;
next:
    i++;
    battleSlot += 0x48;
cond:
    if (i < 0x12) goto body;
}
