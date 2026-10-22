#include "types.h"
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_01ff8554(u32, u32, u32, u32);
void func_02008fb4(u32 ch, u32 dst, u32 val, u32 size) {
    vu32 *ctl;
    u32 irq;
    if (size == 0) {
        return;
    }
    ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    irq = func_02008b2c();
    *(vu32 *)(0x40000e0 + ch * 4) = val;
    func_01ff8554(ch, 0x40000e0 + ch * 4, dst, (size >> 1) | 0x81000000);
    func_02008b40(irq);
    while (*ctl & 0x80000000) {}
}
