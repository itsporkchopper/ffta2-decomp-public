#include "types.h"
extern void func_0200ac2c(u32, void *);
extern s32 func_0200a4e8(void);
extern s32 func_0200ac78(u32, u32);
extern void func_02008b9c(u32);
extern void func_0200a3f4(void);
void func_0200a418(void) {
    func_0200ac2c(7, func_0200a3f4);
    if (func_0200a4e8() == 0) return;
    if (func_0200ac78(7, 1) != 0) return;
    do {
        func_02008b9c(100);
    } while (func_0200ac78(7, 1) == 0);
}
