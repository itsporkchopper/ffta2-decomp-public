#include "types.h"
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
void func_020091fc(u32 ch) {
    u32 irq = func_02008b2c();
    vu32 *ctl = (vu32 *)(0x40000b0 + (ch * 3 + 2) * 4);
    while (*ctl & 0x80000000) {}
    if (ch == 0) {
        vu32 *r = (vu32 *)(0x40000b0 + ch * 12);
        r[0] = 0;
        r[1] = 0;
        r[2] = 0x81400001;
    }
    func_02008b40(irq);
}
