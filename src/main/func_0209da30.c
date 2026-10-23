#include "types.h"
extern u32 func_0209163c(void);
extern void func_02091684(u32 a, u32 b);
extern void func_02091624(u32 a);
s32 func_0209da30(u8 *self, u8 *p) {
    u32 r0 = func_0209163c();
    u32 n = r0;
    if (n >= 0x18) return 0x10;
    if (p[2] != 0) {
        n = (n + 1) & 0xff;
        func_02091684(r0, p[2]);
    }
    if (p[3] != 0) {
        u32 c = n;
        n = (n + 1) & 0xff;
        func_02091684(c, p[3]);
    }
    func_02091624(n);
    return 0x10;
}
