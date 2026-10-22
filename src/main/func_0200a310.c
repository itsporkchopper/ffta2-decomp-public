#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; } data_0211ed80;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
u32 func_0200a310(u32 n) {
    u32 s;
    u32 t;
    s = func_02008b2c();
    t = data_0211ed80.f4;
    if (n > t) {
        if ((n - t) < 0x80000000) n = 0; else n = 1;
    } else {
        n = (t - n) < 0x80000000;
    }
    func_02008b40(s);
    return n;
}
