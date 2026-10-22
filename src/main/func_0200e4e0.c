#include "types.h"

extern void func_02008b9c(u32);
extern s32 func_0200e960(void);
extern void func_0200e5b4(u32 *, u32 *);
extern void func_0200e4b8(u32, u32);
extern s32 func_0200e940(u32);
extern u32 func_0200e2cc(u32, u32, u32);

u32 func_0200e4e0(u32 a, u32 b)
{
    u32 x, y;
    func_02008b9c(0x996a00);
    if (func_0200e960() != 1) {
        func_0200e5b4(&x, &y);
        if (x != 0) {
            func_0200e4b8(0, 0);
        }
        if (y != 0) {
            func_0200e4b8(1, 0);
        }
        if (func_0200e940(1) == 0) {
            do {
                func_02008b9c(0x996a00);
            } while (func_0200e940(1) == 0);
        }
    }
    return func_0200e2cc(0xe, a, b);
}
