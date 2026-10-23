#include "types.h"
extern void func_020e639c(void);
extern void func_02099080(void);
s32 func_0209f440(u8 *self, u8 *cmd) {
    func_020e639c();
    *(void **)(self + 0x1c) = (void *)func_02099080;
    return 0x15;
}
