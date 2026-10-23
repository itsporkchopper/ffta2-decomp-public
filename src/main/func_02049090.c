#include "types.h"
extern u32 func_02049018(u32 a, u32 *b, u32 c);
extern void func_0201ff60(u32 a, u32 b, u32 c);
extern void func_0204905c(u32 a, u32 b);
extern void func_0201ffe8(u32 a);
u32 func_02049090(u32 a, u32 *b, u32 c, u32 (*d)(u32))
{
    u32 h, r;
    h = func_02049018(a, b, c);
    if (h == 0) return 0;
    r = d(*b);
    func_0201ff60(h, r, *b);
    func_0204905c(h, c);
    func_0201ffe8(h);
    return r;
}
