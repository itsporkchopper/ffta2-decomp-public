#include "types.h"
extern u32 func_02091894(void);
extern s32 func_0211344c(u32 h, u32 a, u32 b);
s32 func_0209e3a0(u8 *self, u8 *p) {
    u32 h = func_02091894();
    if (func_0211344c(h, p[2] | (p[3] << 8) | (p[4] << 16) | (p[5] << 24), p[6]) != 0) {
        *(s32 *)(self + 0x10) += (s16)(p[7] | (p[8] << 8));
    }
    return 0x10;
}
