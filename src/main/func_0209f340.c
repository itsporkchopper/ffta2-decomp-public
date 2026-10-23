#include "types.h"
extern void func_02098dec(u32 a, s32 b);
s32 func_0209f340(u8 *self, u8 *cmd) {
    func_02098dec((u16)(cmd[3] | (cmd[4] << 8)), cmd[2]);
    return 0x10;
}
