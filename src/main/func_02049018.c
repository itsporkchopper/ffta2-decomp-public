#include "types.h"
extern void func_02048fec(u32 a);
extern u32 func_0201fe38(u32 a);
extern u32 func_0201fea0(u32 a);
extern void func_0201ffe8(u32 a);
u32 func_02049018(u32 a, u32 *out, u32 c)
{
    u32 r;
    func_02048fec(c);
    r = func_0201fe38(a);
    *out = func_0201fea0(r);
    if (*out == 0) {
        func_0201ffe8(r);
        r = 0;
    }
    return r;
}
