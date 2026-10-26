#include "types.h"
typedef struct { s32 v[3]; } R;
extern const s32 data_02119b74[];
extern s32 func_02002b70(s32 x);
extern s32 func_02002b60(s32 a, s32 b);
#define FM(a, b) ((s32)(((s64)(a) * (b) + 0x800) >> 12))
void func_020437f0(s32 *out, R *m) {
    volatile R *vm = (volatile R *)m;
    s32 a = vm[0].v[0];
    s32 b = vm[1].v[1];
    s32 c = vm[2].v[2];
    s32 tr;
    s32 s, inv, i, j, k, d0, d1, d2;
    tr = a + b + c;
    if (tr >= 0) {
        s = func_02002b70(tr + 0x1000);
        out[3] = (s32)((((s64)s << 11) + 0x800) >> 12);
        inv = func_02002b60(0x800, s);
        d0 = m[2].v[1] - m[1].v[2];
        out[0] = FM(d0, inv);
        d1 = m[0].v[2] - m[2].v[0];
        out[1] = FM(d1, inv);
        d2 = m[1].v[0] - m[0].v[1];
        out[2] = FM(d2, inv);
    } else {
        i = 0;
        if (m[1].v[1] > m[0].v[0]) i = 1;
        if (m[2].v[2] > m[i].v[i]) i = 2;
        j = data_02119b74[i];
        k = data_02119b74[j];
        s = func_02002b70(m[i].v[i] - (m[j].v[j] + m[k].v[k]) + 0x1000);
        out[i] = s >> 1;
        inv = s;
        if (s != 0) inv = func_02002b60(0x800, s);
        out[j] = FM(m[i].v[j] + m[j].v[i], inv);
        out[k] = FM(m[k].v[i] + m[i].v[k], inv);
        out[3] = FM(m[k].v[j] - m[j].v[k], inv);
    }
}
