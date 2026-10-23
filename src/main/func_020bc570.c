#include "types.h"
extern u8 *func_020bca94(void);
extern u8 *func_020b5278(u8 *o, u32 k);
extern u32 func_020b4e18(u8 *o, u32 m);
static inline BOOL z(u8 *o) {
    return func_020b4e18(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
void func_020bc570(void) {
    u8 *p = func_020bca94();
    u8 *o;
    s32 i;
    s32 n;
    n = 1;
    i = 0;
    goto cond;
body:
    o = func_020b5278(p, 0x4a);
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
