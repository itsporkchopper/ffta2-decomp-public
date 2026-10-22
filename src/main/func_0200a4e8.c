#include "types.h"
extern s32 func_02007740(void);
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
BOOL func_0200a4e8(void) {
    u32 s;
    u32 v;
    if (func_02007740() == 0) return 1;
    s = func_02008b2c();
    *(vu32 *)0x4fff200 = 0x10;
    v = *(vu32 *)0x4fff200;
    func_02008b40(s);
    if (v != 0) return 1;
    return 0;
}
