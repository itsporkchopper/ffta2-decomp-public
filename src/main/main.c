#include "types.h"

extern void func_0201d8b4(void);
extern void func_02040630(u32);
extern void func_0201d9b0(void);
extern void func_0201e0ac(u32);
extern void func_02041e44(void *, u32);
extern void func_020065f4(u32, void *);
extern void func_02020818(void);
extern void func_0201f5bc(void);
extern void func_0201d8a4(void);
extern void func_0201d990(void);
extern void func_0201f3a8(void);
extern void func_0201d968(void);
extern void func_02004d64(void);
extern void func_0201e8a8(void);
extern void func_020ca554(void);
extern void func_02113d8c(void);
extern void func_0201d9d0(u32, u32);
extern void func_0201edbc(void);
extern void func_0201e25c(u32);
extern void func_0201d6c0(void);
extern u32 data_02126000;

void main(void) {
    u32 *p;
    u32 z, one;
    func_0201d8b4();
    func_02040630(0);
    func_0201d9b0();
    func_0201e0ac(0x100);
    func_02041e44((void *)0, 1);
    func_020065f4(1, func_0201d6c0);
    func_02020818();
    func_0201f5bc();
    func_0201d8a4();
    func_0201d990();
    func_0201f3a8();
    func_0201d968();
    z = 0;
    one = 1;
    p = &data_02126000;
    for (;;) {
        func_02004d64();
        func_0201e8a8();
        func_020ca554();
        func_02113d8c();
        func_0201d9d0(z, z);
        func_0201edbc();
        *p = *p + 1;
        func_0201e25c(one);
    }
}
