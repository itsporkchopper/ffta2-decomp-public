#include "types.h"

extern u8 *data_ov005_02138dc0;
extern s32 func_020cad30(s32);
extern s32 func_020e88e8(s32);
extern u8 *func_020cb738(s32);
extern u8 *func_020cb6c4(s32);
extern u32 func_0201eb88(s32);
extern void func_ov005_02135c10(s32);

void func_ov005_02135cd4(s32 v, s32 k)
{
    s32 idx;
    s32 sum;
    u8 *p;
    u8 *q;
    u32 r;
    if (v == 0) return;
    if (func_020cad30(v) == 0) return;
    idx = func_020e88e8(v);
    if (idx == 0x20) return;
    p = func_020cb738((data_ov005_02138dc0 + idx)[0x10]);
    sum = p[0];
    q = func_020cb6c4(idx);
    if (k == 2) sum += q[5];
    if (k == 5) sum += q[6];
    if (k == 9) sum += q[7];
    if (k == 10) sum += q[8];
    if (k == 0x11) sum += q[9];
    if (sum > 99) sum = 99;
    if (sum == 0) return;
    r = func_0201eb88(0);
    if (r % 100 > sum) return;
    func_ov005_02135c10(idx);
}
