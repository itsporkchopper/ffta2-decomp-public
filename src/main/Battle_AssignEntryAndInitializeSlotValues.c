#pragma opt_lifetimes off
#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
void Battle_AssignEntryAndInitializeSlotValues(u16 val) {
    s32 c;
    u8 *p;
    u8 *o;
    s32 i;
    s32 b;
    s32 a;
    s32 zero;
    p = BattleSlot_GetArray();
    i = 0;
    goto c1;
b1:
    o = (u8 *)BattleSlot_GetProperty(p, 0x4a);
    if (z(o)) goto n1;
    b = 0;
    a = 0;
    if (!has(o, 1)) {
        if (!has(o, 4)) a = 1;
    }
    if (a != 0) {
        if (!has(o, 0x20)) b = 1;
    }
    if (b != 0) *(u16 *)(o + 0x18) = val;
n1:
    i++;
    p += 0x48;
c1:
    if (i < 0x12) goto b1;
    p = BattleSlot_GetArray();
    i = zero = 0;
    goto c2;
b2:
    o = (u8 *)BattleSlot_GetProperty(p, 0x4a);
    if (z(o)) goto n2;
    if (has(o, 0x40)) goto n2;
    c = 0;
    if (has(o, 0x20)) {
        if (has(o, 0x1000)) c = 1;
    }
    if (c != 0) goto n2;
    *(u16 *)(p + 4) = Unit_GetProperty(o, 0x1d);
    *(u16 *)(p + 6) = zero;
n2:
    i++;
    p += 0x48;
c2:
    if (i < 0x12) goto b2;
}
