#include "types.h"
extern void func_02098f4c(s32 a);
s32 func_0209f37c(u8 *self, u8 *cmd) {
    func_02098f4c(cmd[2]);
    return 0x10;
}
