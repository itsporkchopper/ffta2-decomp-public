#include "types.h"
extern u8 *func_02094160(s32 a);
extern u32 *Unit_GetProperty(u8 *p, s32 a);
s32 func_0209f848(u8 *self, u8 *cmd) {
    u32 *p = Unit_GetProperty(func_02094160(cmd[2]), 1);
    if (p != 0) {
        if (cmd[3] != 0) {
            p[5] |= 0x4000;
        } else {
            p[5] &= ~0x4000;
        }
    }
    return 0x10;
}
