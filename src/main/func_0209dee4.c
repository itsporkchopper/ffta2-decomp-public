#include "types.h"
extern void func_02094ca0(s32 a, s32 b);
extern u32 Unit_ResolveSelector(u32 a);
extern void func_02094bec(u32 a, s32 b, s32 c);
s32 func_0209dee4(u8 *self, u8 *p) {
    s32 b3 = p[3];
    s32 a = (b3 & 1) != 0;
    s32 b = ((b3 >> 1) & 1) != 0;
    if (p[2] == 0xff) {
        func_02094ca0(a, b);
    } else {
        func_02094bec(Unit_ResolveSelector(p[2]), a, b);
    }
    return 0x10;
}
