#include "types.h"
extern u32 Unit_GetProperty(u32 o, u32 m);
extern u32 UnitData_GetProperty(u32 a, u32 b, u32 c);
extern s32 func_020bbb00(u32 o, u32 a, u32 b, s32 id, s32 s0, s32 s1, s32 s2, s32 s3, s32 s4);
extern char data_0211aa04[];
static inline BOOL z(u32 o) {
    return Unit_GetProperty(o, 6) == 0;
}
s32 func_020bbde8(u32 o, s32 id, s32 p2, s32 p3, s32 e0, s32 e1, s32 e2) {
    u32 x;
    u32 y;
    s32 r;
    if (o == 0 || z(o)) {
        x = UnitData_GetProperty(0, p3, 0x5a) & 0xff;
        y = 0xff;
    } else {
        x = Unit_GetProperty(o, 5) & 0xff;
        y = Unit_GetProperty(o, 4) & 0xff;
    }
    r = func_020bbb00(o, x, y, id, p2, p3, e0, e1, e2);
    if (o == 0 || z(o)) return 0;
    if (r < 0 || r >= 0xc8) {
        if (r == -2) return (s32)data_0211aa04;
        return 0;
    }
    { s32 t = Unit_GetProperty(o, 0x26); t += 4; return t + r; }
}
