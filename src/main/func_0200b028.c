#include "types.h"
s32 func_0200b028(u8 *a, u8 *b, u32 n) {
    u32 i;
    for (i = 0; i < n; i++) {
        u32 x = a[i] - 0x41;
        u32 y = b[i] - 0x41;
        if (x <= 0x19) x += 0x20;
        if (y <= 0x19) y += 0x20;
        if (x != y) return x - y;
    }
    return 0;
}
