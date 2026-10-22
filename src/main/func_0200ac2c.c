#include "types.h"
extern u32 data_021208c8[];
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
void func_0200ac2c(u32 i, u32 cb) {
    u32 irq = func_02008b2c();
    u32 *m = (u32 *)0x27ffc00;
    data_021208c8[i] = cb;
    if (cb != 0) {
        m[0xe2] |= 1 << i;
    } else {
        m[0xe2] &= ~(1 << i);
    }
    func_02008b40(irq);
}
