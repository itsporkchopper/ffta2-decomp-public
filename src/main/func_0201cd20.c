#include "types.h"

extern u32 func_0200aae4(u32 a, u32 b);
extern void func_0200aab0(u32 a, u32 b, u32 c);
extern void func_02009ce4(u32 a, u32 b);

void func_0201cd20(u32 a, u32 b, u32 c, u32 d)
{
    if (a == func_0200aae4(c, d)) {
        func_0200aab0(c, d, 0);
    }
    func_02009ce4(a, a + b);
}
