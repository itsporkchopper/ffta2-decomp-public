#include "types.h"
extern u32 data_0211ecfc[];
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
u64 func_02008634(void) {
    u32 irq;
    volatile u16 cnt;
    volatile u64 hi;
    irq = func_02008b2c();
    cnt = *(vu16 *)0x04000100;
    hi = (*(volatile u64 *)(data_0211ecfc + 2)) & 0x0000ffffffffffffULL;
    if ((*(vu32 *)0x04000214 & 8) && !(cnt & 0x8000)) {
        hi++;
    }
    func_02008b40(irq);
    return (hi << 16) | cnt;
}
