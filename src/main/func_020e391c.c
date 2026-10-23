#include "types.h"
void func_020e391c(u8 *o) {
    if (o == 0) return;
    *(u32 *)(o + 0xc4) &= ~1;
    *(u32 *)(o + 0xc4) |= 1;
}
