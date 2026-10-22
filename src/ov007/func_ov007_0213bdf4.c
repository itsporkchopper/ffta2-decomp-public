#include "types.h"

extern void *func_020b1888(void *, int);
extern void func_020b0b90(void *, int);

void func_ov007_0213bdf4(u8 *a, u32 b)
{
    if (a == 0) {
        return;
    }
    if (a[0x7c] != 7) {
        return;
    }
    a[0x85] = b;
    func_020b0b90(func_020b1888(a + 0x24, 5), (u8)(b + 0x20));
}
