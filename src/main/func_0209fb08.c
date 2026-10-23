#include "types.h"
extern u8 *func_02094160(s32 a);
s32 func_0209fb08(u8 *self, u8 *cmd) {
    u16 *p = (u16 *)func_02094160(cmd[2]);
    if (p != 0) p[5] &= ~0x800;
    return 0x10;
}
