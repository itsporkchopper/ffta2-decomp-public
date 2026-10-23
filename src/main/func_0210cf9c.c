#include "types.h"

extern u16 func_02006b38(void);
extern void func_0200f610(u32 a);
extern void func_0200f620(u32 a);
extern u32 func_0200fc14(u32 a);
extern void func_0200f5c4(void);
extern u32 func_0200fbd8(void);
extern s32 func_0200fbec(void);

static inline BOOL chk(void)
{
    return (func_0200fbd8() & 0xff) == 1;
}

s32 func_0210cf9c(u16 *p)
{
    u32 r;
    *p = func_02006b38();
    func_0200f610(*p);
    r = func_0200fc14(0x1001);
    if (r == 0) func_0200f5c4();
    func_0200f620(*p);
    if (r == 0) return -1;
    if (!chk()) return -1;
    if (func_0200fbd8() != 0x1001) return 0x1000 - 0x1001 + 0;
    return func_0200fbec() - 0x40;
}
