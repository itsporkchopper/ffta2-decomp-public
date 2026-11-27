#include "types.h"
u32 MenuWidget_TryGetCompositeMenuResult(u8 *a, u8 *b)
{
    u8 v = a[0x85];
    if (v == 0) return 0;
    switch (v) {
    case 0:
        return 0;
    default:
        break;
    }
    b[0] = v;
    b[1] = a[0x84];
    *(u16 *)(b + 2) = *(u16 *)(a + 0x86);
    return 1;
}
