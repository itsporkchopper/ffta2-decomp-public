#include "types.h"

extern void *func_020b1888(void *, s32);
extern void func_020b039c(void *);

s32 func_ov011_0213d2c4(u8 *self) {
    func_020b039c(func_020b1888(self + 0x24, 0x1f));
    return 0;
}
