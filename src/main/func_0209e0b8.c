#include "types.h"
extern u32 Unit_ResolveSelector(u32 a);
extern void func_0206dfec(u32 a, s32 b);
s32 func_0209e0b8(u8 *self, u8 *p) {
    s32 b = (s8)p[3];
    u32 id = p[2];
    u32 q = Unit_ResolveSelector(id);
    func_0206dfec(q, b);
    return 0x10;
}
