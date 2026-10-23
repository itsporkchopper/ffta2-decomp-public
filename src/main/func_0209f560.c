#include "types.h"
extern s32 func_02098f2c(u8 a);

s32 func_0209f560(u8 *self, u8 *cmd) {
    if (func_02098f2c(cmd[2] != 0 ? 2 : 1) != 0) { *(s32 *)(self + 8) = 1; return 0x12; }
    return 0x10;
}
