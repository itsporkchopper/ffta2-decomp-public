#include "types.h"
extern void func_020dfba4(s32 a);
extern void func_020dfbe8(void);
s32 func_0209f130(u8 *self, u8 *cmd) {
    func_020dfba4(cmd[2]);
    *(void **)(self + 0x1c) = (void *)func_020dfbe8;
    return 0x15;
}
