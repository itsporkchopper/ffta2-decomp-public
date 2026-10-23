#include "types.h"
extern void func_020f6068(s32 a);
extern void func_020f6050(s32 a);
s32 func_0209f6a4(u8 *self, u8 *cmd) {
    if (cmd[3] != 0) {
        func_020f6068(cmd[2]);
    } else {
        func_020f6050(cmd[2]);
    }
    return 0x10;
}
