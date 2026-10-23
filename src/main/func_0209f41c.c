#include "types.h"
extern void func_020e6328(s32 a);
extern void func_02099068(void);
s32 func_0209f41c(u8 *self, u8 *cmd) {
    func_020e6328(cmd[2]);
    *(void **)(self + 0x1c) = (void *)func_02099068;
    return 0x15;
}
