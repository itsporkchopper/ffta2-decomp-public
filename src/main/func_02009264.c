#include "types.h"
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
void func_02009264(u32 ch) {
    u32 irq = func_02008b2c();
    vu16 *c = (vu16 *)(0x40000b0 + (ch * 6 + 5) * 2);
    *c &= ~0x3a00;
    *c &= ~0x8000;
    *c;
    *c;
    if (ch == 0) {
        vu32 *r = (vu32 *)(0x40000b0 + ch * 12);
        r[0] = 0;
        r[1] = 0;
        r[2] = 0x81400001;
    }
    func_02008b40(irq);
}
