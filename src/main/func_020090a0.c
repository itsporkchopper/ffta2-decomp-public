#include "types.h"
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_020091fc(u32);
extern void func_0200667c(u32, void (*)(u32), u32);
extern void func_01ff8530(u32, u32, u32, u32);
void func_020090a0(u32 ch, u32 dst, u32 val, u32 size, void (*cb)(u32), u32 arg) {
    u32 irq;
    if (size == 0) {
        if (cb != 0) {
            cb(arg);
        }
        return;
    }
    func_020091fc(ch);
    if (cb != 0) {
        func_0200667c(ch, cb, arg);
        irq = func_02008b2c();
        *(vu32 *)(0x40000e0 + ch * 4) = val;
        func_01ff8530(ch, 0x40000e0 + ch * 4, dst, (size >> 2) | 0xc5000000);
        func_02008b40(irq);
    } else {
        irq = func_02008b2c();
        *(vu32 *)(0x40000e0 + ch * 4) = val;
        func_01ff8530(ch, 0x40000e0 + ch * 4, dst, (size >> 2) | 0x85000000);
        func_02008b40(irq);
    }
}
