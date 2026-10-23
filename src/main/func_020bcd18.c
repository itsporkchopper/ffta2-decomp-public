#include "types.h"
extern u8 *func_020bcbc8(void);
u32 func_020bcd18(u32 x, u32 y) {
    u8 *p = func_020bcbc8();
    if (x >= 0x10) return 0;
    if (y >= 0x10) return 0;
    return (p + (x + y * 16))[8];
}
