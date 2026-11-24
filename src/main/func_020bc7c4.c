#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u8 *BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u8 *o, u32 m);
extern s32 Unit_TestFlagSafe(u8 *o, u32 k);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
s32 func_020bc7c4(u32 a, s32 b) {
    u8 *p;
    u8 *o;
    s32 n;
    s32 i;
    s32 f;
    s32 g;
    p = BattleSlot_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    o = BattleSlot_GetProperty(p, 0x4a);
    if (z(o)) goto next;
    if (has(o, 0x20)) goto next;
    if (Unit_TestFlagSafe(o, 1) != 0) goto next;
    if (Unit_TestFlagSafe(o, 2) != 0) goto next;
    if (has(o, 0x100)) goto next;
    if (b != 0) {
        f = 0;
        g = 0;
        if (!has(o, 1)) {
            if (!has(o, 4)) g = 1;
        }
        if (g != 0) {
            if (!has(o, 0x20)) f = 1;
        }
        if (f != 0) goto next;
        if (has(o, 4)) goto next;
    }
    if (a == (Unit_GetProperty(o, 5) & 0xff)) n++;
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
    return n;
}
