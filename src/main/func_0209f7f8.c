#include "types.h"
extern void func_020cac64(s32 a);
s32 func_0209f7f8(u8 *self, u8 *cmd) {
    func_020cac64(cmd[2]);
    return 0x10;
}
