#include "types.h"
extern s32 func_02045f50(u8 *buf, s32 a, s32 b, s32 c, s32 j, s32 d, s32 e, s32 f, s32 g);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
BOOL func_020455fc(s32 a, s32 b, u16 c, u16 d, s32 e, s32 f, s32 g) {
    u8 buf[0x200];
    u8 *p1 = buf + 1;
    u32 ug = (u8)g;
    u32 uf = (u8)f;
    u8 *p0 = buf;
    s32 j = 0;
    s32 n;
    s32 k;
    BOOL found;
    goto cj;
bj:
    n = func_02045f50(buf, a, b, c, j, d, e, f, g);
    if (n == 0) return 0;
    found = 0;
    k = 0;
    goto ck;
bk:
    if (uf == p0[k * 2] && ug == p1[k * 2]) {
        found = 1;
        goto done;
    }
    k++;
ck:
    if (k < n) goto bk;
done:
    if (found == 0) return 0;
    j++;
cj:
    if (j < 2) goto bj;
    return 1;
}
