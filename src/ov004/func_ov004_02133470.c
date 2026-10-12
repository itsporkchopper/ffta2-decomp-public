#include "types.h"
extern void func_ov004_02133440(u8 *a);
extern void func_0203cc98(u8 *a);
extern void func_0203d0f0(u8 *a);
extern void func_0203f180(u8 *a);
void func_ov004_02133470(u8 *p) {
    u8 *a = *(u8 **)(p + 8);
    func_ov004_02133440(a);
    func_0203cc98(a);
    func_0203d0f0(a);
    func_0203f180(a + 0x1ec + 0x3c00);
}
