#include "types.h"
extern void func_020e63cc(s32 a);
extern void func_02099098(void);
s32 func_0209f460(u8 *self, u8 *cmd) {
    func_020e63cc((s16)(cmd[2] | (cmd[3] << 8)));
    *(void **)(self + 0x1c) = (void *)func_02099098;
    return 0x15;
}
