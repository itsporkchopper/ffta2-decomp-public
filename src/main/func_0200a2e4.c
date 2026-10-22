#include "types.h"
extern struct { u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u32 f14; u32 f18; u32 f1c; u32 f20; } data_0211ed80;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
u32 func_0200a2e4(void) {
    u32 r;
    u32 s;
    s = func_02008b2c();
    if (data_0211ed80.f8 == 0) {
        r = data_0211ed80.f4;
    } else {
        r = data_0211ed80.f20;
    }
    func_02008b40(s);
    return r;
}
