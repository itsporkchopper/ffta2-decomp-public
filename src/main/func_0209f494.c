#include "types.h"
extern void func_02057584(u32 a);
extern void func_02091a7c(s32 a);
s32 func_0209f494(u8 *self, u8 *cmd) {
    func_02057584(cmd[2] | (cmd[3] << 8) | (cmd[4] << 16) | (cmd[5] << 24));
    func_02091a7c(0);
    return 0x10;
}
