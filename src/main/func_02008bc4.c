#include "types.h"
extern u16 data_0211ed2c[];
extern void func_0200ab20(void);
extern s32 func_0200ac78(u32, u32);
extern void func_0200ac2c(u32, void *);
extern void func_02008c18(void);
void func_02008bc4(void) {
    if (data_0211ed2c[1] != 0) return;
    data_0211ed2c[1] = 1;
    func_0200ab20();
    while (func_0200ac78(0xc, 1) == 0) {}
    func_0200ac2c(0xc, func_02008c18);
}
