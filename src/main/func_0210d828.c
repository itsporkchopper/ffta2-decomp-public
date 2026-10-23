#include "types.h"

extern u32 func_0210d568(void *p, u32 n);
extern void func_0210d16c(u32 a, u32 b, void *c, u32 d, u32 e);

void func_0210d828(u32 a, u32 *p, u32 n, u32 b)
{
    *p = 0;
    *p = func_0210d568(p, 0xdc);
    func_0210d16c(a, b, p, 0xdc, n * 0xdc);
}
