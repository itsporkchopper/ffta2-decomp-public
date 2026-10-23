#include "types.h"
extern void func_02097344(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
s32 func_0209e7d8(u8 *self, u8 *p) {
    s32 b3 = p[3];
    s32 b2 = p[2];
    s32 b4 = p[4];
    s32 e = (b3 >> 4) & 0xf;
    s32 f = b4 & 0xf;
    s32 g = (b4 >> 4) & 0xf;
    func_02097344((b2 >> 1) & 1, b2 & 1, (b2 >> 2) & 7, b3 & 0xf, e, f, g);
    return 0x10;
}
