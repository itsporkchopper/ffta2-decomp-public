#include "types.h"
extern struct { u32 f0; } data_02121388;
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern BOOL func_02010834(void);
extern void func_020082f0(u32, u32);
void func_02010b5c(u32 a) {
    u32 irq = func_02008b2c();
    data_02121388.f0 = a;
    if (func_02010834() == 0) {
        func_020082f0(0xf000, a != 0 ? 0x1000 : 0x5000);
    }
    func_02008b40(irq);
}
