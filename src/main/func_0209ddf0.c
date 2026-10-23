#include "types.h"
extern s32 func_02096f28(u32 a, s32 b, s32 c, s16 d, s16 e, s16 f, s32 g);
s32 func_0209ddf0(u8 *self, u8 *p) {
    s32 b7 = p[7];
    s32 g = ((b7 >> 2) & 1) != 0;
    s32 c = ((b7 >> 1) & 1) != 0;
    s32 b = (b7 & 1) != 0;
    s32 r = func_02096f28(p[2], b, c, p[3] | (p[4] << 8), p[5] | (p[6] << 8), p[8] | (p[9] << 8), g);
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = r;
    self[0xc] = 1;
    return 0x1c;
}
