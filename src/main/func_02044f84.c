#include "types.h"
extern u32 *func_020bca88(void);
extern u32 func_020b4e18(u32 o, u32 m);
extern s32 func_020b5424(u32 o, s32 k);
static inline BOOL has(u32 o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
#pragma opt_lifetimes off
#pragma opt_propagation off
#pragma opt_strength_reduction off
#pragma opt_common_subs off
s32 func_02044f84(u8 *out, u32 a, u8 x, u8 y, s32 flag) {
    s32 fl;
    s32 i;
    s32 n;
    u32 o;
    fl = flag;
    i = n = 0;
    goto cond;
body:
    o = func_020bca88()[i];
    if (o == 0) goto next;
    if (!has(o, 8)) goto next;
    if (has(o, 0x20)) goto next;
    if (func_020b5424(o, 0x2e) == 0xff) goto next;
    if (func_020b5424(o, 0x2f) == 0xff) goto next;
    if (a == o && fl == 0) goto next;
    if (out != 0) {
        if (a == o) {
            out[n * 2] = x;
            out[n * 2 + 1] = y;
        } else {
            out[n * 2] = func_020b5424(o, 0x2e);
            out[n * 2 + 1] = func_020b5424(o, 0x2f);
        }
    }
    n++;
next:
    i++;
cond:
    if (i < 0x12) goto body;
    return n;
}
