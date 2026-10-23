#include "types.h"
extern u8 *func_020bcbc8(void);
void func_020bcc14(u8 m, u32 x, u32 y) {
    u8 *p = func_020bcbc8();
    if (x < 0x10 && y < 0x10) {
        u8 *q = p + 8;
        q[x + y * 16] &= ~m;
    }
}
