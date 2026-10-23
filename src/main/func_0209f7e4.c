#include "types.h"
extern void func_020941b8(void);
s32 func_0209f7e4(u8 *self, u8 *cmd) {
    *(void **)(self + 0x1c) = (void *)func_020941b8;
    return 0x15;
}
