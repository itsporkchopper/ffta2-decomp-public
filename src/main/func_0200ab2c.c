#include "types.h"
extern u16 data_021208c4;
extern u32 data_021208c8[];
extern u32 func_02008b2c(void);
extern void func_02008b40(u32);
extern void func_02006798(u32);
extern void func_020065f4(u32, void *);
extern void func_02006738(u32);
extern void func_0200ad24(void);
void func_0200ab2c(void) {
    u32 irq = func_02008b2c();
    if (data_021208c4 == 0) {
        u8 *b = (u8 *)0x27ffc00;
        vu16 *sync = (vu16 *)0x4000180;
        s32 i;
        s32 t;
        u32 v;
        s32 n;
        data_021208c4 = 1;
        *(u32 *)(b + 0x388) = 0;
        for (i = 0; i < 32; i++) data_021208c8[i] = 0;
        *(vu16 *)0x4000184 = 0xc408;
        func_02006798(0x40000);
        func_020065f4(0x40000, func_0200ad24);
        func_02006738(0x40000);
        n = 0;
        for (;;) {
            v = *sync & 0xf;
            *sync = v << 8;
            if (v == 0 && n > 4) break;
            t = 1000;
            while ((*sync & 0xf) == v) {
                if (t <= 0) {
                    n = 0;
                    break;
                }
                t--;
            }
            n++;
        }
    }
    func_02008b40(irq);
}
