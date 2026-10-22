#include "types.h"
extern void func_02009264(u32);
extern s32 func_0200e58c(void);
extern void func_02008b9c(u32);
extern void func_020107ac(u32, u32);
extern void func_02008e98(void);
void func_020106c0(void) {
    u32 f = 1;
    s32 r;
    func_02009264(0);
    func_02009264(f);
    func_02009264(2);
    func_02009264(3);
    if (((*(u16 *)0x27fffa8 & 0x8000) >> 15) != 0) {
        r = func_0200e58c();
        if (r == 4) {
            do {
                func_02008b9c(0xa3a47);
                r = func_0200e58c();
            } while (r == 4);
        }
        if (r == 0) f = 0;
    }
    if (f != 0) {
        func_020107ac(1, 1);
    }
    func_02008e98();
}
