#include "types.h"
extern void func_020941b8(void);
s32 func_0209e85c(u8 *self, u8 *p) {
    *(void **)(self + 0x1c) = (void *)func_020941b8;
    *(s32 *)(self + 8) = 1;
    self[0xc] = p[2];
    return 0x1e;
}
