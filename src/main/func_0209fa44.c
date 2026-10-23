#include "types.h"
extern void *func_02094160(s32 a);
extern s32 func_02094a18(void *p, u32 a, u32 b, u32 c, s32 d, s32 e);
#pragma opt_lifetimes off
#pragma opt_propagation off
s32 func_0209fa44(u8 *self, u8 *cmd) {
    u8 b5 = cmd[5];
    void *p = func_02094160(cmd[2]);
    u32 b = (b5 >> 1) & 0x1f;
    u32 c = b5 & 1;
    s32 r = func_02094a18(p, (u16)(cmd[3] | (cmd[4] << 8)), b, c, 0, 1);
    *(s32 *)(self + 8) = r;
    return 0x1c;
}
