#include "types.h"

extern void func_0201d8b4(void);
extern void func_02040630(u32);
extern void func_0201d9b0(void);
extern void func_0201e0ac(u32);
extern void func_02041e44(void *, u32);
extern void OS_SetIrqFunction(u32, void *);
extern void func_02020818(void);
extern void func_0201f5bc(void);
extern void func_0201d8a4(void);
extern void func_0201d990(void);
extern void func_0201f3a8(void);
extern void func_0201d968(void);
extern void func_02004d64(void);
extern void func_0201e8a8(void);
extern void Touch_Update(void);
extern void func_02113d8c(void);
extern void func_0201d9d0(u32, u32);
extern void func_0201edbc(void);
extern void func_0201e25c(u32);
extern void func_0201d6c0(void);
extern u32 data_02126000;
extern char abs_00000000[];

void main(void) {
    func_0201d8b4();
    func_02040630(0);
    func_0201d9b0();
    func_0201e0ac(0x100);
    func_02041e44((void *)abs_00000000, 1);
    OS_SetIrqFunction(1, func_0201d6c0);
    func_02020818();
    func_0201f5bc();
    func_0201d8a4();
    func_0201d990();
    func_0201f3a8();
    func_0201d968();
    for (;;) {
        func_02004d64();
        func_0201e8a8();
        Touch_Update();
        func_02113d8c();
        func_0201d9d0(0, 0);
        func_0201edbc();
        data_02126000++;
        func_0201e25c(1);
    }
}
