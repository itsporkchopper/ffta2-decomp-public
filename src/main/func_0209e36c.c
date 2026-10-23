#include "types.h"
extern void func_02113414(u32 a, u16 b, u32 c, u32 d);
extern void func_020918a4(void);
s32 func_0209e36c(u8 *self, u8 *p) {
    func_02113414(p[2], p[3] | (p[4] << 8), 0, 0);
    func_020918a4();
    return 0x10;
}
