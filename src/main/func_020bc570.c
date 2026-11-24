#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u8 *BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
void func_020bc570(void) {
    u8 *p = BattleSlot_GetArray();
    u8 *o;
    s32 i;
    s32 n;
    n = 1;
    i = 0;
    goto cond;
body:
    o = BattleSlot_GetProperty(p, 0x4a);
    if (z(o)) goto next;
    if (has(o, 1)) {
        o[9] = n;
        n++;
        goto next;
    }
    if (has(o, 4)) o[9] = 0;
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
}
