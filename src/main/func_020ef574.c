#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern u32 func_020b51d4(u32);
extern u32 func_020ef63c(u32, u32, u32, u32, u32, u32, u32);
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
static inline BOOL m20(u32 a) { return (Unit_GetProperty(a, 8) & 0x20) != 0; }
u32 func_020ef574(u32 a, u32 b, u32 c, u32 d)
{
    u32 w, x, y, z;
    if (z6(a) || m20(a)) return 1;
    w = Unit_GetProperty(a, 4);
    x = Unit_GetProperty(a, 6);
    y = func_020b51d4(a);
    z = Unit_GetProperty(a, 0x29);
    return func_020ef63c(w & 0xff, x & 0xff, y, (u16)z, b, c, d);
}
