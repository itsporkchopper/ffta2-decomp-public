#include "types.h"

extern void func_02004b84(u32, s32, s32);

void func_0208a410(s32 a, s32 m)
{
    if (a < -16) {
        a = -16;
    } else if (a > 16) {
        a = 16;
    }
    if (m == 0) {
        func_02004b84(0x4000050, 0x3f, 0);
        func_02004b84(0x4001050, 0x3f, 0);
        return;
    }
    if (m & 2) {
        func_02004b84(0x4000050, 0x3f, a);
    }
    if (m & 4) {
        func_02004b84(0x4001050, 0x3f, a);
    }
}
