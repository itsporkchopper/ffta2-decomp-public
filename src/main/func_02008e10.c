#include "types.h"
extern u32 data_0211ed30;
extern u16 data_0211ed34[];
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern s32 func_02008dd4(u32);
void func_02008e10(u32 mask, u32 val) {
    u32 m;
    u32 irq;
    s32 n;
    irq = func_02008b2c();
    m = mask & data_0211ed30 & 0x1ff;
w:
    n = 31 - func_02008dd4(m);
    if (n >= 0) {
        u32 bit = ~(1 << n);
        m &= bit;
        if (val == data_0211ed34[n]) {
            data_0211ed34[n] = 0;
            data_0211ed30 &= bit;
        }
        goto w;
    }
    func_02008b40(irq);
}
