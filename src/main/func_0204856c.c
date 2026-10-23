#include "types.h"
extern s32 func_02002b60(s32 a, s32 b);
static inline s32 fxm(s32 a, s32 b) { return (s32)(((s64)a * b + 0x800) >> 12); }
void func_0204856c(s32 *o0, s32 *o1, s32 *o2, s32 f0, s32 f1, s32 f2, s32 t0, s32 t1, s32 t2, s32 t)
{
    *o0 = f0 + func_02002b60(fxm((t0 - f0), t), 0x1f000);
    *o1 = f1 + func_02002b60(fxm((t1 - f1), t), 0x1f000);
    *o2 = f2 + func_02002b60(fxm((t2 - f2), t), 0x1f000);
    if (*o0 < 0) {
        *o0 = 0;
    } else if (*o0 > 0x1f000) {
        *o0 = 0x1f000;
    }
    if (*o1 < 0) {
        *o1 = 0;
    } else if (*o1 > 0x1f000) {
        *o1 = 0x1f000;
    }
    if (*o2 < 0) {
        *o2 = 0;
    } else if (*o2 > 0x1f000) {
        *o2 = 0x1f000;
    }
}
