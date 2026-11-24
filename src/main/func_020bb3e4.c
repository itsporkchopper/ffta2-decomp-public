#include "types.h"
extern u8 *BattleSlot_GetArray(void);
extern u32 BattleSlot_GetProperty(u8 *o, u32 k);
extern u32 Unit_GetProperty(u32 o, u32 m);
static inline BOOL z(u32 o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u32 o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
s32 func_020bb3e4(u32 *out, s32 max, BOOL (*pred)(u32)) {
    u8 *p;
    u32 o;
    s32 n;
    s32 i;
    s32 f;
    p = BattleSlot_GetArray();
    n = 0;
    i = 0;
    goto cond;
body:
    o = BattleSlot_GetProperty(p, 0x4a);
    if (z(o)) goto next;
    if (has(o, 0x20)) goto next;
    f = 0;
    if (has(o, 0x20)) {
        if (has(o, 0x1000)) f = 1;
    }
    if (f != 0) goto next;
    if (pred(o) == 0) goto next;
    if (out != 0) out[n] = o;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    p += 0x48;
cond:
    if (i < 0x12) goto body;
end:
    return n;
}
