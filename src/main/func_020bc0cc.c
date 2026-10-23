#include "types.h"
extern u32 func_020b4e18(u8 *o, u32 m);
extern u32 func_020b5980(u8 *o, u32 k);
extern u32 func_020b5278(u8 *o, u32 k);
static inline BOOL z(u8 *o) {
    return func_020b4e18(o, 6) == 0;
}
static inline BOOL has(u8 *o, u32 m) {
    return (func_020b4e18(o, 8) & m) != 0;
}
void func_020bc0cc(u8 *o) {
    u8 *p;
    u32 v;
    if (z(o)) return;
    if (has(o, 0x40)) return;
    if (func_020b5980(o, 1) != 0) return;
    p = (u8 *)func_020b4e18(o, 1);
    if (p == 0) return;
    v = func_020b5278(p, 0x31) + 1;
    if (v > 0xff) v = 0xff;
    p[0xb] = v;
}
