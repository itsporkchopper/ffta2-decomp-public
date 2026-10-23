#include "types.h"
extern u8 *func_020bcbc8(void);
void func_020bcd4c(u32 a, u8 v) {
    u8 *p = func_020bcbc8();
    p[a & 7] = v;
}
