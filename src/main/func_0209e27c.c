#include "types.h"
extern void func_020917fc(u16 a);
extern void func_0209181c(u32 a);
s32 func_0209e27c(u8 *self, u8 *p) {
    u32 c = p[4];
    func_020917fc(p[2] | (p[3] << 8));
    func_0209181c(c);
    return 0x10;
}
