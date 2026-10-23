#include "types.h"
extern void func_02009594(void *p, s32 v, u32 n);
extern u32 func_020f32c0(u16 id);
void func_020f33cc(u8 *out, s32 *out2)
{
    u8 c[6];
    s32 i;
    u8 *p;
    u32 acc, sum, k, r;
    func_02009594(c, 0, 6);
    i = 0;
    goto c0;
b0:
    r = func_020f32c0(i);
    i++;
    if (r != 7 && r != 8) c[r]++;
c0:
    if (i < 0x200) goto b0;
    sum = c[0] + c[1];
    acc = 0;
    *out2 = acc;
    if (sum >= 14u) {
        *out = 2;
        return;
    }
    k = 2;
    p = c;
    goto cond;
body:
    sum = acc + p[k];
    if (sum >= 14u) {
        *out2 = 14 - acc;
        goto done;
    }
    k = (u8)(k + 1);
    acc = sum;
cond:
    if (k < 6) goto body;
done:
    *out = k;
}
