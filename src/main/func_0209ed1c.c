#include "types.h"
extern void func_02088168(u32 a, u32 b, u32 c);
s32 func_0209ed1c(void *s, u8 *a) {
    s32 v = a[2]; u8 hi; u32 z = 0; u32 k = 0x4650;
    hi = (v >> 4) & 0xf;
    if (hi != 0) k = z;
    func_02088168(z + (v & 0xf), k, z);
    return 0x10;
}
