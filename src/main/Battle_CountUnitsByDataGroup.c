#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u8 *BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern s32 Unit_TestFlagSafe(u8 *o, u32 k);
static inline BOOL z(u8 *unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u8 *unit, u32 m) {
    return (Unit_GetProperty(unit, 8) & m) != 0;
}
s32 Battle_CountUnitsByDataGroup(u32 unitDataGroupId, s32 b) {
    u8 *battleSlot;
    u8 *unit;
    s32 n;
    s32 i;
    s32 f;
    s32 g;
    battleSlot = BattleSlot_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 0x20)) goto next;
    if (Unit_TestFlagSafe(unit, 1) != 0) goto next;
    if (Unit_TestFlagSafe(unit, 2) != 0) goto next;
    if (has(unit, 0x100)) goto next;
    if (b != 0) {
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
    if (unitDataGroupId == (Unit_GetProperty(unit, 5) & 0xff)) n++;
next:
    i++;
    battleSlot += 0x48;
cond:
    if (i < 0x12) goto body;
    return n;
}
