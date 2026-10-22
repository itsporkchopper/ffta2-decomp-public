#include "types.h"

u8 *func_02011e24(u8 *p, u32 c, u32 n)
{
    u8 ch = c;
    if (n != 0) {
        do {
            if (*p++ == ch) return p - 1;
        } while (--n != 0);
    }
    return 0;
}
