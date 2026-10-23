#include "types.h"
extern void func_02097628(u32 a, u32 b);
extern void func_020976a0(u32 a);
s32 func_0209e830(u8 *self, u8 *p) {
    u32 b = p[3];
    u32 a = p[2];
    if (b != 0) func_02097628(a, b);
    else func_020976a0(a);
    return 0x10;
}
