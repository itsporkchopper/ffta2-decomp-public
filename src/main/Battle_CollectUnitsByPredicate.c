#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u32 o, u32 m);
static inline BOOL z(u32 unit) {
    return Unit_GetProperty(unit, 6) == 0;
}
static inline BOOL has(u32 unit, u32 m) {
    return (Unit_GetProperty(unit, 8) & m) != 0;
}
#pragma opt_strength_reduction off
s32 Battle_CollectUnitsByPredicate(u32 *out, s32 max, BOOL (*pred)(u32)) {
    u8 *battleSlot;
    u32 unit;
    s32 n;
    s32 i;
    s32 f;
    battleSlot = BattleSlot_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    unit = BattleSlot_GetProperty(battleSlot, 0x4a);
    if (z(unit)) goto next;
    if (has(unit, 0x20)) goto next;
    f = 0;
    if (has(unit, 0x20)) {
        if (has(unit, 0x1000)) f = 1;
    }
    if (f != 0) goto next;
    if (pred(unit) == 0) goto next;
    if (out != 0) out[n] = unit;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    battleSlot += 0x48;
cond:
    if (i < 0x12) goto body;
end:
    return n;
}
