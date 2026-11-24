#include "types.h"
extern u32 Unit_GetProperty(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return Unit_GetProperty(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (Unit_GetProperty(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
BOOL func_020bc154(u8 *o, u32 id) {
    s32 i;
    u32 h;
    if (z(o) || has(o, 0x20)) return 0;
    if (id == 0) return 0;
    i = 0;
    goto cond;
body:
    h = ((u16 *)(o + 0x44))[i];
    if (h != 0) {
        if (id == h) return 1;
    }
    i++;
cond:
    if (i < 5) goto body;
    return 0;
}
