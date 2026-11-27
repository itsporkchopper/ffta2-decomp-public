#include "types.h"
extern struct { u8 pad[0x20]; u8 *buf; u32 used; } data_0212e4b0;
void *Text_AllocateFontResourceBytes(u32 n)
{
    u8 *b;
    u32 u;
    n = (n + 3) & ~3;
    b = data_0212e4b0.buf;
    if (b == 0 || (u = data_0212e4b0.used, u + n > 0x2400)) {
        return 0;
    }
    data_0212e4b0.used = u + n;
    return b + u;
}
