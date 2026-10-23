#include "types.h"
extern void func_02088994(void);
extern void func_020ab6e8(void);
s32 func_0209f80c(u8 *self, u8 *cmd) {
    func_02088994();
    *(void **)(self + 0x1c) = (void *)func_020ab6e8;
    return 0x15;
}
