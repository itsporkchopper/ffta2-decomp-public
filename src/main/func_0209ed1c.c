#include "types.h"
extern void func_02088168(u32 a, u32 b, u32 c);
extern char abs_00004650[];
s32 func_0209ed1c(void *s, u8 *a) {
    u32 v = a[2];
    u32 k = (s32)abs_00004650;
    if (((v >> 4) & 0xf) != 0) k = 0;
    func_02088168(v & 0xf, k, 0);
    return 0x10;
}
