#include "types.h"

extern void func_02059d14(void *o, u32 a, u32 b);
extern u32 func_020591ac(u32 a);
extern u32 func_020591cc(u32 a);
extern u32 func_02059280(u32 a);
extern u32 UnitActor_GetDirection(u32 a);
extern void func_02059be4(void *o, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

void func_0205e060(void *o, u32 a)
{
    u32 f1, f2, r6;
    func_02059d14(o, a, 1);
    if (func_020591ac(a) != 0) {
        f1 = 4;
    } else {
        f1 = 0;
    }
    if (func_020591cc(a) != 0) {
        f2 = 2;
    } else {
        f2 = 0;
    }
    r6 = func_02059280(a);
    func_02059be4(o, a, r6, UnitActor_GetDirection(a), (u8)(f2 | f1), 0, 0);
    func_02059d14(o, a, 0);
}
