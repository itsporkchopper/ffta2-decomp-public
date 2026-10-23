#include "types.h"
extern u32 func_020b4e18(u32, u32);
extern u32 func_020b51d4(u32);
extern u32 func_020ef63c(u32, u32, u32, u32, u32, u32, u32);
static inline BOOL z6(u32 a) { return func_020b4e18(a, 6) == 0; }
static inline BOOL m20(u32 a) { return (func_020b4e18(a, 8) & 0x20) != 0; }
u32 func_020ef574(u32 a, u32 b, u32 c, u32 d)
{
    u32 w, x, y, z;
    if (z6(a) || m20(a)) return 1;
    w = func_020b4e18(a, 4);
    x = func_020b4e18(a, 6);
    y = func_020b51d4(a);
    z = func_020b4e18(a, 0x29);
    return func_020ef63c(w & 0xff, x & 0xff, y, (u16)z, b, c, d);
}
