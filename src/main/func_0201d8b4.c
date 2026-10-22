#include "types.h"

extern void func_02007f88(void);
extern void func_02007bf4(void);
extern void func_020067f8(u32 a);
extern void func_0201eeb4(void);
extern void func_02008544(void);
extern void func_02008760(void);
extern void func_02008ad0(void);
extern void func_02003348(void);
extern void func_0200334c(void);
extern void func_02003500(void);
extern void func_02006738(u32 a);
extern void func_0200c120(u32 a);
extern void func_0201e858(void);
extern void func_0201e8a8(void);
extern void func_020034cc(u32 a);
extern void func_02041e88(void);
extern void func_020ca4f8(void);
extern void func_0208668c(void);
extern void func_02113d2c(void);
extern void func_02113e64(void);
extern u32 data_0211b984;
extern u8 data_02125a24[];

void func_0201d8b4(void)
{
    func_02007f88();
    func_02007bf4();
    func_020067f8(0x40);
    func_0201eeb4();
    func_02008544();
    func_02008760();
    func_02008ad0();
    func_02003348();
    data_0211b984 = 3;
    func_0200334c();
    func_02003500();
    *(vu32 *)0x04001000 &= ~0x10000;
    func_02006738(1);
    *(vu16 *)0x04000208;
    *(vu16 *)0x04000208 = 1;
    func_0200c120(2);
    func_0201e858();
    func_0201e8a8();
    func_020034cc(1);
    func_02041e88();
    func_020ca4f8();
    data_02125a24[0] = 0;
    data_02125a24[1] = 0;
    func_0208668c();
    func_02113d2c();
    func_02113e64();
}
