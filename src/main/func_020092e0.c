#include "types.h"
extern void func_02008e98(void);
void func_020092e0(s32 a, u32 b) {
    vu32 *p = (vu32 *)0x40000b8;
    s32 i;
    for (i = 0; i < 3; i++, p += 3) {
        u32 v;
        if (i == a) {
            continue;
        }
        v = *p;
        if ((v & 0x80000000) && ((v &= 0x38000000) == b)) {
            continue;
        }
        if (v == 0x8000000 && b == 0x10000000) {
            continue;
        }
        if (v == 0x10000000 && b == 0x8000000) {
            continue;
        }
        if (v == 0x18000000 || v == 0x20000000 || v == 0x28000000 || v == 0x30000000 || v == 0x38000000 || v == 0x8000000 || v == 0x10000000) {
            func_02008e98();
        }
    }
}
