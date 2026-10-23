#include "types.h"
extern void func_020d3a6c(u16 a);
s32 func_0209d954(u32 a, u8 *p) {
    func_020d3a6c(p[2] | (p[3] << 8));
    return 0x10;
}
