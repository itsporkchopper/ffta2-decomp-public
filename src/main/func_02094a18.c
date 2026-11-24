#include "types.h"
extern u32 Unit_GetProperty(u32, u32);
extern void func_0206e100();
extern u32 func_0206deac();
extern void func_0206e6ac();
static inline BOOL z6(u32 a) { return Unit_GetProperty(a, 6) == 0; }
u32 func_02094a18(u32 a, u32 b, u32 c, s32 d, u8 e, s32 f)
{
    s32 v;
    if (!z6(a)) {
        v = d != 0 ? 4 : 0;
        if (e != 0) v |= 0x40;
        func_0206e100(a);
        if (c == 0x1f) c = func_0206deac(a);
        func_0206e6ac(a, b, c, v, 0);
        if ((v & 4) == 0 && f == 0) func_0206e100(a);
    }
    return a;
}
