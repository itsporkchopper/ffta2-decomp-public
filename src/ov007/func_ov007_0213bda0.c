#include "types.h"

extern void *UiElement_FindById(void *, int);
extern void func_020b0c0c(void *, int, int, int, u32);

void func_ov007_0213bda0(u8 *a, u32 b)
{
    if (a == 0) {
        return;
    }
    if (a[0x7c] != 7) {
        return;
    }
    a[0x84] = b;
    func_020b0c0c(UiElement_FindById(a + 0x24, 6), 0xc, 1, 0, b);
}
