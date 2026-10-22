#include "types.h"
extern u32 func_0201b158(u32 a, u32 b, u32 c);
extern u32 func_0201c654(u32 a, u32 b);
extern void func_0201b190(u32 a);
u32 func_0201c498(u32 start, u32 size)
{
    u32 a;
    u32 end;
    u32 n;
    u32 h;
    a = start + 3;
    end = start + size;
    a &= ~3;
    if (a > end) return 0;
    n = end - a;
    if (n < 0x10) return 0;
    h = func_0201b158(a + 0x10, n - 0x10, 0);
    if (h == 0) return 0;
    if (func_0201c654(a, h) != 0) return a;
    func_0201b190(h);
    return 0;
}
