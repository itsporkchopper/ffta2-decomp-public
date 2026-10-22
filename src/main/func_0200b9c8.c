#include "types.h"
u32 func_0200b9c8(u8 *s, s32 n) {
    u32 r = 0;
    if (n <= 3) {
        s32 i;
        for (i = 0; i < n; i++) {
            u32 c = s[i];
            u32 t;
            if (c == 0) break;
            t = c - 0x41;
            if (t <= 0x19) t += 0x61;
            else t += 0x41;
            r |= t << (i * 8);
        }
    }
    return r;
}
