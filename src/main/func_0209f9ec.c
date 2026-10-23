#include "types.h"
extern s32 func_0209c6b0(void);
extern void func_0209c65c(void);
s32 func_0209f9ec(u8 *self, u8 *cmd) {
    if (cmd[2] != 0) {
        if (func_0209c6b0() != 0) return 0x10;
        *(void **)(self + 0x1c) = (void *)func_0209c6b0;
        return 0x15;
    }
    func_0209c65c();
    return 0x10;
}
