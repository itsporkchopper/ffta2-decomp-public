#include "types.h"
extern u8 *func_020bd280(void);
extern u32 func_020b4e18(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return func_020b4e18(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
#pragma opt_strength_reduction off
s32 func_020bb158(u32 a, u8 **out, s32 max) {
    u8 *o = func_020bd280();
    s32 n = 0;
    s32 i = 0;
    goto cond;
body:
    if (z(o)) goto next;
    if (has(o, 0x20)) goto next;
    if (a != (u16)func_020b4e18(o, 0x12)) goto next;
    if (has(o, 4)) goto next;
    if (has(o, 1)) goto next;
    if (out != 0) out[n] = o;
    n++;
    if (n > max) {
        n = max;
        goto end;
    }
next:
    i++;
    o += 0x11c;
cond:
    if (i < 0x18) goto body;
end:
    return n;
}
