#include "types.h"
extern u8 *func_020672ec(void);
extern void func_01ff9218(void *, const void *, ...);
extern u8 *func_0205d828(u8 *, u32);
extern void func_02042858(u32, s8 *, s8 *);
extern void func_0205d83c(u8 *, u8 *, u8 *);
extern void func_0205dac0(u8 *, u8 *, u8, u8, u32);
extern void func_0206087c(u8 *, u8 *, u8 *, u32, u32);
extern void func_0205cca8(u8 *);
extern const u8 data_0211c4fc[];
s32 func_02068c58(u8 *self)
{
    struct { u8 s4, s5; s8 s6, s7; u8 buf[8]; u32 s10, s14, s18; } L;
    u8 *h;
    u32 x, y, z;
    func_01ff9218(self, data_0211c4fc, &L.s18, &L.s14, &L.s10);
    h = func_0205d828(func_020672ec() + 0x9db8, L.s18);
    *(u32 *)(self + 0x208) = 0;
    if (h != 0) {
        func_02042858(L.s14, &L.s7, &L.s6);
        func_0205d83c(h, &L.s5, &L.s4);
        z = 0;
        L.buf[1] = z;
        x = L.s5 + L.s7;
        L.buf[6] = (u8)x;
        y = L.s4 + L.s6;
        L.buf[3] = y;
        L.buf[7] = (u8)y;
        L.buf[2] = x;
        L.buf[5] = 0xff;
        func_0205dac0(h, L.buf, L.s5, L.s4, z);
        {
            u8 *a = func_020672ec();
            u8 *b = func_020672ec();
            func_0206087c(a + 0x9db8, h, L.buf, L.s10, *(u32 *)(b + 0xc90c));
        }
        *(u32 *)(self + 0x208) = 1;
        func_0205cca8(h);
    }
    return 2;
}
