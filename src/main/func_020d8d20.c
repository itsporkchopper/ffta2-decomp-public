#include "types.h"
extern void func_01ff9218(void *, const char *, ...);
extern const char data_0211dd10[];
extern void func_0206e6ac(u32 a, u32 b, u32 c, u32 d, u32 e);
s32 func_020d8d20(void *s)
{
    s32 a, b, c, d, e;
    func_01ff9218(s, data_0211dd10, &a, &b, &c, &d, &e);
    func_0206e6ac(a, (u16)b, c & 0xff, ((d ? 2 : 0) | (e ? 4 : 0)) & 0xff, 0);
    return 2;
}
