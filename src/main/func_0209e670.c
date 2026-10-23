#include "types.h"
extern void func_0206d970(u32 a);
extern void func_020951fc(u8 a, u8 b, u8 c);
extern s32 func_02095470(u8 *a, u32 b, u8 c, s8 d, s32 e, s32 f, s32 g);
s32 func_0209e670(u8 *self, u8 *p) {
    s8 lo, hi, t, c, n;
    s32 r;
    lo = p[3] & 0xf;
    hi = (p[3] >> 4) & 0xf;
    t = p[4] & 0x1f;
    c = 0x10;
    if (lo == hi) c = lo;
    func_0206d970(1);
    if (lo < hi) {
        func_020951fc(c, lo, (s8)(lo + 1));
        lo += 2;
        goto c1;
    b1:
        func_020951fc(c, c, lo);
        lo++;
    c1:
        if (lo <= hi) goto b1;
    } else if (lo > hi) {
        func_020951fc(c, lo, (s8)(lo - 1));
        lo -= 2;
        goto c2;
    b2:
        func_020951fc(c, c, lo);
        lo--;
    c2:
        if (lo >= hi) goto b2;
    }
    r = func_02095470(self + 0x20, p[2], c, t, ((p[4] >> 5) & 1) != 0, 0, ((p[4] >> 6) & 1) != 0);
    if (r == 0) return 0x10;
    *(s32 *)(self + 8) = r;
    return 0x1d;
}
